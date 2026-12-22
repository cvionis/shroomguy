#include "base/base_inc.h"
#include "os/os_inc.h"
#include "font/font_inc.h"
#include "render/render_inc.h"
#include "sound/sound_inc.h"
#include "game/game_inc.h"
#include "editor/editor_inc.h"

#include "base/base_inc.cpp"
#include "os/os_inc.cpp"
#include "font/font_inc.cpp"
#include "render/render_inc.cpp"
#include "sound/sound_inc.cpp"
#include "game/game_inc.cpp"
#include "editor/editor_inc.cpp"

struct AppState {
  B32 quit;

  Arena *arena;
  OS_Handle window;
  R_Context *renderer;
  R_Context *ui_renderer; // @Note: Flushed after 'renderer' so the UI is always on top of the map
  R_Font *font;

  G_Input input;
  G_AssetContext *assets;
  G_MapStorage maps;
  G_MapStorage *saved_maps; // What's currently on disk
  B32 unsaved_changes;

  ED_Mode mode;
  ED_Layout layout;
  ED_MenuControl menu_ctrl;
  ED_ChoiceControl choice_ctrl;
  ED_MapControl map_ctrl;

  G_Level *levels; // Indexed by map; G_MAPS_MAX entries

  ED_UndoContext undo;

  // @Todo: Put these in ED_LevelSelectControl
  S32 dragging_map_idx = -1;
  V2F32 drag_mouse_start;
  V2F32 drag_offset_start;
};

static void
ed_run_command(AppState *app, ED_Command command)
{
  ED_ChoiceControl *choice_ctrl = &app->choice_ctrl;
  ED_MapControl *map_ctrl = &app->map_ctrl;
  G_TileMap *map = ed_map_get(&app->maps, map_ctrl->current_map_idx);

  switch (command) {
    case ED_Command_Save: {
      if (g_maps_write(&app->maps, ED_DEFAULT_MAPS_PATH)) {
        MemoryCopyStruct(app->saved_maps, &app->maps);
      }
    }break;
    case ED_Command_Exit: {
      app->quit = 1;
    }break;

    case ED_Command_Undo: {
      ed_undo_pop(&app->undo, map);
      map_ctrl->painting = 0;
    }break;
    case ED_Command_ToggleErase: {
      choice_ctrl->erase = !choice_ctrl->erase;
    }break;
    case ED_Command_ClearMap: {
      ed_undo_push(&app->undo, map);
      U32 tokens_count = map->width * map->height;
      for (U32 token_idx = 0; token_idx < tokens_count; token_idx += 1) {
        map->tokens[token_idx] = G_TileToken_Empty;
      }
    }break;

    case ED_Command_ZoomIn: {
      ed_map_ctrl_zoom(map_ctrl, map, ED_ZOOM_STEP);
    }break;
    case ED_Command_ZoomOut: {
      ed_map_ctrl_zoom(map_ctrl, map, -ED_ZOOM_STEP);
    }break;
    case ED_Command_CenterMap: {
      ed_map_ctrl_center(map_ctrl, map, app->layout.viewport);
    }break;
    case ED_Command_TogglePalette: {
      choice_ctrl->hidden = !choice_ctrl->hidden;
      F32 dst_width = ED_PALETTE_WIDTH;
      if (choice_ctrl->hidden) {
        dst_width = 0;
      }
      g_transition_f32_start(&choice_ctrl->visible_width_transition, choice_ctrl->visible_width, dst_width, 0.123f, G_TransitionCurve_QuinticEaseInOut);
    }break;
    case ED_Command_LevelSelect: {
      app->mode = (ED_Mode)!(U32)app->mode;
      app->dragging_map_idx = -1;

      // Populate levels
      G_TileMap *maps = app->maps.maps;
      S32 map_count = 5; //(S32)storage->count; // @Note: Temporary // @Todo: Need to track actual count
      for (S32 map_idx = 0; map_idx < map_count; map_idx += 1) {
        app->levels[map_idx] = g_level_from_tilemap(&maps[map_idx]);
        app->levels[map_idx].map = &maps[map_idx];
      }
    }break;

    case ED_Command_PreviousMap: {
      ed_map_ctrl_select(map_ctrl, &app->undo, map_ctrl->current_map_idx - 1);
    }break;
    case ED_Command_NextMap: {
      ed_map_ctrl_select(map_ctrl, &app->undo, map_ctrl->current_map_idx + 1);
    }break;
    case ED_Command_ColumnAppendLeft:
    case ED_Command_ColumnAppendRight:
    case ED_Command_RowAppendTop:
    case ED_Command_RowAppendBottom:
    case ED_Command_ColumnRemoveLeft:
    case ED_Command_ColumnRemoveRight:
    case ED_Command_RowRemoveTop:
    case ED_Command_RowRemoveBottom: {
      ed_tilemap_resize(map, &app->undo, command);
      map_ctrl->painting = 0;
    }break;
  }
}

static void
ed_update_mode_level(AppState *app, G_Input *input, B32 menu_open)
{
  ed_choice_ctrl_update(&app->choice_ctrl, app->layout.palette, input);
  ed_map_ctrl_update(&app->map_ctrl, &app->choice_ctrl, &app->maps, &app->undo, app->layout.viewport, menu_open, input);
}

static void
ed_update_mode_level_select(AppState *app, G_Input *input, B32 menu_open)
{
  G_MapStorage *storage = &app->maps;
  S32 map_count = 5; // @Note: Temporary
  G_TileMap *maps = storage->maps;

  F32 scale = 16;
  RectF32 viewport = app->layout.viewport;

  V2F32 mouse = {
    (F32)input->mouse.x,
    (F32)input->mouse.y
  };

  // Begin dragging
  if (g_mouse_pressed(input, G_MouseButton_Left) && !menu_open && ed_point_in_rect(mouse.x, mouse.y, viewport)) {
    app->dragging_map_idx = -1;

    for (S32 map_idx = 0; map_idx < map_count; map_idx += 1) {
      G_TileMap *map = &maps[map_idx];

      F32 x0 = viewport.x0 + scale * map->level_select_offset.x;
      F32 y0 = viewport.y0 + scale * map->level_select_offset.y;
      F32 x1 = x0 + scale * map->width;
      F32 y1 = y0 + scale * map->height;

      if (mouse.x >= x0 && mouse.x < x1 && mouse.y >= y0 && mouse.y < y1) {
        app->dragging_map_idx = map_idx;
        app->drag_mouse_start = mouse;
        app->drag_offset_start = map->level_select_offset;
        break;
      }
    }
  }

  if (app->dragging_map_idx >= 0) {
    if (g_mouse_down(input, G_MouseButton_Left)) {
      G_TileMap *map = &maps[app->dragging_map_idx];

      F32 dx = (mouse.x - app->drag_mouse_start.x) / scale;
      F32 dy = (mouse.y - app->drag_mouse_start.y) / scale;

      map->level_select_offset.x = app->drag_offset_start.x + dx;
      map->level_select_offset.y = app->drag_offset_start.y + dy;
    }
    else {
      app->dragging_map_idx = -1;
    }
  }
}

static void
ed_render_mode_level(AppState *app, R_Context *renderer, G_AssetContext *assets)
{
  R_Font *font = app->font;
  ED_MapControl *map_ctrl = &app->map_ctrl;
  G_TileMap *map = ed_map_get(&app->maps, map_ctrl->current_map_idx);

  ed_map_ctrl_render(renderer, assets, &app->maps, map_ctrl);
  ed_choice_ctrl_render(app->ui_renderer, font, assets, app->layout.palette, &app->choice_ctrl);

  //
  // Viewport text
  //

  RectF32 viewport = app->layout.viewport;
  RectF32 top_rect = rect_f32(viewport.x0 + ED_PAD, viewport.y0, viewport.x1 - ED_PAD, viewport.y0 + ED_BAR_HEIGHT);
  RectF32 bottom_rect = rect_f32(viewport.x0 + ED_PAD, viewport.y1 - ED_BAR_HEIGHT, viewport.x1 - ED_PAD, viewport.y1);

  TempArena tmp = arena_temp_begin(app->arena);

  String8 zoom_str = str8_pushf(tmp.arena, "Zoom: %d%%", (S32)(100.f * map_ctrl->scale / ED_SPRITE_SIZE));
  ed_render_text(renderer, zoom_str, font, 16, top_rect, ED_TextAlign_Right, ED_COLOR_TEXT);

  String8 mode_str = S8("Paint");
  if (app->choice_ctrl.erase) {
    mode_str = S8("Erase");
  }
  String8 position_str = S8("-");
  if (map_ctrl->hovered_tile_idx >= 0) {
    S32 col = map_ctrl->hovered_tile_idx % (S32)map->width;
    S32 row = map_ctrl->hovered_tile_idx / (S32)map->width;
    position_str = str8_pushf(tmp.arena, "%d, %d", col, row);
  }
  String8 info_str = str8_pushf(tmp.arena, "Map: %d - Mode: %s - Position: %s", map_ctrl->current_map_idx, mode_str.data, position_str.data);
  ed_render_text(renderer, info_str, font, 16, bottom_rect, ED_TextAlign_Left, ED_COLOR_TEXT);

  arena_temp_end(tmp);
}

static void
ed_render_bars(AppState *app, R_Context *renderer)
{
  R_Font *font = app->font;
  RectF32 menu_bar = app->layout.menu_bar;
  RectF32 status_bar = app->layout.status_bar;

  ed_render_rect(renderer, menu_bar, ED_COLOR_BAR, 0, 0);
  ed_render_rect(renderer, status_bar, ED_COLOR_BAR, 0, 0);

  String8 file_status_str = S8("Saved");
  String8 status_str = S8("No unsaved changes");
  if (app->unsaved_changes) {
    file_status_str = S8("Unsaved");
    status_str = S8("Unsaved changes");
  }

  TempArena tmp = arena_temp_begin(app->arena);

  String8 maps_name = ED_DEFAULT_MAPS_NAME;
  RectF32 menu_text_rect = rect_f32(menu_bar.x0 + ED_PAD, menu_bar.y0, menu_bar.x1 - ED_PAD, menu_bar.y1);
  String8 file_str = str8_pushf(tmp.arena, "%s - %s", maps_name.data, file_status_str.data);
  ed_render_text(renderer, file_str, font, 16, menu_text_rect, ED_TextAlign_Right, ED_COLOR_TEXT);

  RectF32 status_text_rect = rect_f32(status_bar.x0 + ED_PAD, status_bar.y0, status_bar.x1 - ED_PAD, status_bar.y1);
  ed_render_text(renderer, status_str, font, 16, status_text_rect, ED_TextAlign_Left, ED_COLOR_TEXT);
  String8 mouse_str = str8_pushf(tmp.arena, "Mouse: %d, %d", app->input.mouse.x, app->input.mouse.y);
  ed_render_text(renderer, mouse_str, font, 16, status_text_rect, ED_TextAlign_Right, ED_COLOR_TEXT);

  arena_temp_end(tmp);

  ed_menu_ctrl_render(renderer, font, &app->menu_ctrl, app->mode);
}

static void
ed_render_mode_level_select(AppState *app, R_Context *renderer, G_AssetContext *assets)
{
  G_MapStorage *storage = &app->maps;
  S32 map_count = 5; //(S32)storage->count; // @Note: Temporary // @Todo: Need to track actual count
  G_TileMap *maps = storage->maps;

  F32 scale = 16;
  RectF32 viewport = app->layout.viewport;

  for (S32 map_idx = 0; map_idx < map_count; map_idx += 1) {
    G_TileMap *map = &maps[map_idx];

    F32 x = viewport.x0 + scale * map->level_select_offset.x;
    F32 y = viewport.y0 + scale * map->level_select_offset.y;
    F32 x_center = x + (scale * map->width) * 0.5f;

    G_Level *level = &app->levels[map_idx];
    g_render_level(renderer, assets, level, x, y, scale);

    TempArena tmp = arena_temp_begin(app->arena);
    {
      String8 str = str8_pushf(tmp.arena, "%d", map_idx);
      r_text(renderer, str, app->font, 24, v2f32(x_center, y - 40), v4f32(1,1,1,1), 0);
    }
    arena_temp_end(tmp);
  }

}

function void
update(AppState *app)
{
  OS_Handle window = app->window;
  G_Input *input = &app->input;

  static F32 delta_time = 0.0167f; // @Note: Temporary.

  OS_EventList *events = os_get_events();
  for (OS_Event *e = events->first; e != 0; e = e->next) {
    if (e->kind == OS_EventKind_WindowClose) {
      app->quit = 1;
    }
  }

  g_get_input(window, input, events);

  // @Note: The click that closes a menu also counts as being used by the menu
  B32 menu_open = (app->menu_ctrl.open_menu != ED_Menu_None);
  ED_Command command = ed_menu_ctrl_update(&app->menu_ctrl, app->mode, app->layout.menu_bar, app->font, input);
  menu_open = menu_open || (app->menu_ctrl.open_menu != ED_Menu_None);

  ed_run_command(app, command);

  // Layout
  ED_ChoiceControl *choice_ctrl = &app->choice_ctrl;
  g_transition_f32_update(&choice_ctrl->visible_width_transition, &choice_ctrl->visible_width, delta_time);

  F32 palette_width = choice_ctrl->visible_width;
  if (app->mode == ED_Mode_LevelSelect) {
    palette_width = 0;
  }
  app->layout = ed_layout_make(os_window_client_rect(window), palette_width);

  switch (app->mode) {
    case ED_Mode_Level: {
      ed_update_mode_level(app, input, menu_open);
    }break;
    case ED_Mode_LevelSelect: {
      ed_update_mode_level_select(app, input, menu_open);
    }break;
  }

  app->unsaved_changes = ed_maps_changed(&app->maps, app->saved_maps);
}

function void
render(AppState *app)
{
  OS_Handle window = app->window;
  R_Context *renderer = app->renderer;
  G_AssetContext *assets = app->assets;

  r_set_clear_color(ED_COLOR_VIEWPORT);
  r_set_viewport(os_window_client_rect(window));
  r_begin_frame(renderer);
  r_begin_frame(app->ui_renderer);

  switch (app->mode) {
    case ED_Mode_Level: {
      ed_render_mode_level(app, renderer, assets);
    }break;
    case ED_Mode_LevelSelect: {
      ed_render_mode_level_select(app, renderer, assets);
    }break;
  }

  ed_render_bars(app, app->ui_renderer);

  // Debug printing
  #if 0
  TempArena tmp = arena_temp_begin(app->arena);
  String8 str = str8_pushf(tmp.arena, "Mouse: (%d, %d)", app->input.mouse.x, app->input.mouse.y);
  r_text(renderer, str, app->font, 24, v2f32(20, 500), v4f32(1,1,1,1), 0);
  str = str8_pushf(tmp.arena, "Selected Map: %d", app->dragging_map_idx);
  r_text(renderer, str, app->font, 24, v2f32(20, 540), v4f32(1,1,1,1), 0);
  str = str8_pushf(tmp.arena, "Mouse Down: %d", g_mouse_down(&app->input, G_MouseButton_Left));
  r_text(renderer, str, app->font, 24, v2f32(20, 580), v4f32(1,1,1,1), 0);
  str = str8_pushf(tmp.arena, "Drag Mouse Start: (%.1f,. %.1f)", app->drag_mouse_start.x, app->drag_mouse_start.y);
  r_text(renderer, str, app->font, 24, v2f32(20, 620), v4f32(1,1,1,1), 0);
  arena_temp_end(tmp);
  #endif

  #if 0
  {
    G_TileMap *map = ed_map_get(&app->maps, app->map_ctrl.current_map_idx);
    F32 scale = app->map_ctrl.scale;
    F32 base_x = app->map_ctrl.base_x;
    F32 base_y = app->map_ctrl.base_y;

    F32 x0 = base_x;
    F32 y0 = base_y;
    F32 x1 = x0 + scale * map->width;
    F32 y1 = y0 + scale * map->height;
#if 0
    F32 x0 = base_x;
    F32 y0 = base_y;
    F32 x1 = x0 + map->width;
    F32 y1 = y0 + map->height;
#endif
    TempArena tmp = arena_temp_begin(arena_get_scratch(0,0));

    String8 str = str8_pushf(tmp.arena, "Mouse: (%d, %d)", app->input.mouse.x, app->input.mouse.y);
    r_text(renderer, str, app->font, 24, v2f32(20, 500), v4f32(1,1,1,1), 0);

    str = str8_pushf(tmp.arena, "Mouse Pressed: %d", g_mouse_pressed(&app->input, G_MouseButton_Right));
    r_text(renderer, str, app->font, 24, v2f32(20, 520), v4f32(1,1,1,1), 0);

    str = str8_pushf(tmp.arena, "Mouse Down: %d", g_mouse_down(&app->input, G_MouseButton_Right));
    r_text(renderer, str, app->font, 24, v2f32(20, 540), v4f32(1,1,1,1), 0);

    str = str8_pushf(tmp.arena, "Dragging: %d", app->map_ctrl.dragging);
    r_text(renderer, str, app->font, 24, v2f32(20, 560), v4f32(1,1,1,1), 0);

    str = str8_pushf(tmp.arena, "Map bounds: (%.1f, %.1f), (%.1f, %.1f)", x0,y0,x1,y1);
    r_text(renderer, str, app->font, 24, v2f32(20, 580), v4f32(1,1,1,1), 0);

    str = str8_pushf(tmp.arena, "Map base pos: (%.1f, %.1f)", app->map_ctrl.base_x,app->map_ctrl.base_y);
    r_text(renderer, str, app->font, 24, v2f32(20, 600), v4f32(1,1,1,1), 0);

    str = str8_pushf(tmp.arena, "Map Scale: %.2f", app->map_ctrl.scale);
    r_text(renderer, str, app->font, 24, v2f32(20, 620), v4f32(1,1,1,1), 0);

    arena_temp_end(tmp);
  }
  #endif

  r_flush(renderer);
  r_flush(app->ui_renderer);
  r_end_frame(renderer);
}

void
entry_point(void)
{
  os_init();
  os_gfx_init();
  r_init();

  AppState app = {};

  app.window = os_window_open(S8("Editor"), 1280, 720);
  r_equip_window(app.window);
  app.arena = arena_alloc_default();
  app.renderer = r_context_alloc();
  app.ui_renderer = r_context_alloc();
  app.font = r_font_ttf_parse_and_bake(app.arena, S8("../data/fonts/Ithaca.ttf"));
  app.assets = g_assets_alloc(S8("../data"));

  app.maps = g_maps_read(ED_DEFAULT_MAPS_PATH);
  //app.maps.count = G_MAPS_MAX;
  app.saved_maps = ArenaPushStruct(app.arena, G_MapStorage);
  MemoryCopyStruct(app.saved_maps, &app.maps);
  app.levels = ArenaPushArray(app.arena, G_Level, G_MAPS_MAX);
  app.undo = ed_undo_make();
  G_TileMap *map = ed_map_get(&app.maps, app.map_ctrl.current_map_idx);

  // Initialize choice controls
  {
    app.choice_ctrl.cell_size = 84;
    app.choice_ctrl.cell_pad = 10;
    app.choice_ctrl.sprite_pad = 10;
    app.choice_ctrl.columns_count = 3;
    app.choice_ctrl.visible_width = ED_PALETTE_WIDTH;
  }

  app.layout = ed_layout_make(os_window_client_rect(app.window), app.choice_ctrl.visible_width);

  // Initialize map controls
  {
    app.map_ctrl.scale = 64;
    ed_map_ctrl_center(&app.map_ctrl, map, app.layout.viewport);
  }

  app.mode = ED_Mode_Level;

  while (!app.quit) {
    update(&app);
    render(&app);
  }

  ed_undo_release(&app.undo);
  g_assets_release(app.assets);
  r_context_release(app.ui_renderer);
  r_context_release(app.renderer);
  arena_release(app.arena);
  os_window_close(app.window);
}
