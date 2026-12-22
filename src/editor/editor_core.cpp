//
// Undo system
//

function ED_UndoContext
ed_undo_make(void)
{
  ED_UndoContext undo = {0};

  Arena *arena = arena_alloc_default();
  undo.arena = arena;

  return undo;
}

function void
ed_undo_release(ED_UndoContext *undo)
{
  arena_release(undo->arena);
}

function void
ed_undo_clear(ED_UndoContext *undo)
{
  arena_clear(undo->arena);
  undo->first = 0;
  undo->last = 0;
  undo->free = 0;
  undo->count = 0;
}

function void
ed_undo_push(ED_UndoContext *undo, G_TileMap *map)
{
  ED_UndoNode *n = undo->free;
  SLLStackPopN(undo->free, free_next);
  if (!n) {
    n = ArenaPushStruct(undo->arena, ED_UndoNode);
  }

  U32 tiles_size = map->width * map->height * sizeof(G_TileToken);
  MemoryCopy(n->tokens, map->tokens, tiles_size);
  n->width = map->width;
  n->height = map->height;

  SLLQueuePushFrontN(undo->first, undo->last, n, stack_next);
  undo->count += 1;
}

function void
ed_undo_pop(ED_UndoContext *undo, G_TileMap *map)
{
  ED_UndoNode *n = undo->first;
  if (n) {
    if (map) {
      map->width = n->width;
      map->height = n->height;

      U32 tiles_size = map->width * map->height * sizeof(G_TileToken);
      MemoryCopy(map->tokens, n->tokens, tiles_size);

      SLLQueuePopN(undo->first, undo->last, stack_next);
      SLLStackPushN(undo->free, n, free_next);
      undo->count -= 1;
    }
  }
}

//
// Tilemap growing/shrinking helpers
//

function void
ed_tilemap_column_append_left(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = (width+1)*height; // After resizing
  S32 src_row_size = sizeof(G_TileToken)*width;

  G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);
  MemoryCopyStruct(tmp, map);

  for (S32 idx = 0; idx < tiles_count; idx += 1) {
    map->tokens[idx] = G_TileToken_Bedrock;
  }

  map->width += 1;

  for (S32 row = 0; row < height; row += 1) {
    S32 dst_off = row*(width+1)+1;
    S32 src_off = row*width;

    MemoryCopy(map->tokens+dst_off, tmp->tokens+src_off, src_row_size);
  }
}

function void
ed_tilemap_column_append_right(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = (width+1)*height; // After resizing

  S32 src_row_size = sizeof(G_TileToken)*width;

  G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);
  MemoryCopyStruct(tmp, map);

  for (S32 idx = 0; idx < tiles_count; idx += 1) {
    map->tokens[idx] = G_TileToken_Bedrock;
  }

  map->width += 1;

  for (S32 row = 0; row < height; row += 1) {
    S32 dst_off = row*(width+1);
    S32 src_off = row*width;

    MemoryCopy(map->tokens+dst_off, tmp->tokens+src_off, src_row_size);
  }
}

function void
ed_tilemap_column_remove_left(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = width*height;

  if (tiles_count) {
    S32 new_width = width - 1;
    S32 row_size = sizeof(G_TileToken)*new_width;

    G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);
    MemoryCopyStruct(tmp, map);

    MemoryZero(map->tokens, sizeof(G_TileToken)*tiles_count);
    map->width = new_width;

    for (S32 row = 0; row < height; row += 1) {
      S32 dst_off = row*new_width;
      S32 src_off = row*width+1;

      MemoryCopy(map->tokens+dst_off, tmp->tokens+src_off, row_size);
    }
  }
}

function void
ed_tilemap_column_remove_right(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = width*height;

  if (tiles_count) {
    S32 new_width = width - 1;
    S32 row_size = sizeof(G_TileToken)*new_width;

    G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);
    MemoryCopyStruct(tmp, map);

    MemoryZero(map->tokens, sizeof(G_TileToken)*tiles_count);
    map->width = new_width;

    for (S32 row = 0; row < height; row += 1) {
      S32 dst_off = row*new_width;
      S32 src_off = row*width;

      MemoryCopy(map->tokens+dst_off, tmp->tokens+src_off, row_size);
    }
  }
}

function void
ed_tilemap_row_append_top(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = width*(height+1); // After resizing
  S32 src_row_size = sizeof(G_TileToken)*width;

  G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);

  MemoryCopyStruct(tmp, map);

  for (S32 idx = 0; idx < tiles_count; idx += 1) {
    map->tokens[idx] = G_TileToken_Bedrock;
  }

  map->height += 1;

  for (S32 row = 0; row < height; row += 1) {
    S32 src_off = row*width;
    S32 dst_off = (row+1)*width;

    MemoryCopy(map->tokens+dst_off, tmp->tokens+src_off, src_row_size);
  }
}

function void
ed_tilemap_row_append_bottom(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = width*(height+1); // After resizing
  S32 src_row_size = sizeof(G_TileToken)*width;

  G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);
  MemoryCopyStruct(tmp, map);

  for (S32 idx = 0; idx < tiles_count; idx += 1) {
    map->tokens[idx] = G_TileToken_Bedrock;
  }

  map->height += 1;

  for (S32 row = 0; row < height; row += 1) {
    S32 off = row*width;
    MemoryCopy(map->tokens+off, tmp->tokens+off, src_row_size);
  }
}

function void
ed_tilemap_row_remove_top(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = width*height;

  if (tiles_count) {
    S32 row_size = sizeof(G_TileToken)*width;

    G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);
    MemoryCopyStruct(tmp, map);

    MemoryZero(map->tokens, sizeof(G_TileToken)*tiles_count);
    map->height -= 1;

    for (S32 row = 1; row < height; row += 1) {
      S32 src_off = row*width;
      S32 dst_off = (row-1)*width;

      MemoryCopy(map->tokens+dst_off, tmp->tokens+src_off, row_size);
    }
  }
}

function void
ed_tilemap_row_remove_bottom(Arena *arena, G_TileMap *map)
{
  S32 width = map->width;
  S32 height = map->height;
  S32 tiles_count = width*height;

  if (tiles_count) {
    S32 row_size = sizeof(G_TileToken)*width;
    S32 new_height = height - 1;

    G_TileMap *tmp = ArenaPushStruct(arena, G_TileMap);
    MemoryCopyStruct(tmp, map);

    MemoryZero(map->tokens, sizeof(G_TileToken)*tiles_count);
    map->height = new_height;

    for (S32 row = 0; row < new_height; row += 1) {
      S32 off = row*width;

      MemoryCopy(map->tokens+off, tmp->tokens+off, row_size);
    }
  }
}

//
// Layout
//

function ED_Layout
ed_layout_make(RectU32 client_rect, F32 palette_width)
{
  ED_Layout result = {0};

  F32 width = (F32)(client_rect.x1 - client_rect.x0);
  F32 height = (F32)(client_rect.y1 - client_rect.y0);

  F32 y0 = ED_BAR_HEIGHT;
  F32 y1 = height - ED_BAR_HEIGHT;
  F32 palette_x = width - palette_width;

  result.menu_bar   = rect_f32(0, 0, width, y0);
  result.viewport   = rect_f32(0, y0, palette_x, y1);
  result.palette    = rect_f32(palette_x, y0, palette_x + ED_PALETTE_WIDTH, y1);
  result.status_bar = rect_f32(0, y1, width, height);

  return result;
}

//
// Commands and menus
//

// Commands that edit or view a single map do nothing in level select
function B32
ed_command_enabled(ED_Command command, ED_Mode mode)
{
  B32 result = 1;

  if (mode == ED_Mode_LevelSelect) {
    result = 0;
    switch (command) {
      case ED_Command_Save:
      case ED_Command_Exit:
      case ED_Command_LevelSelect: {
        result = 1;
      }break;
    }
  }

  return result;
}

function ED_Command
ed_menu_ctrl_update(ED_MenuControl *ctrl, ED_Mode mode, RectF32 menu_bar, R_Font *font, G_Input *input)
{
  ED_Command result = ED_Command_Null;

  F32 mx = (F32)input->mouse.x;
  F32 my = (F32)input->mouse.y;
  B32 mouse_pressed = g_mouse_pressed(input, G_MouseButton_Left);

  //
  // Titles
  //

  F32 title_pad = 10;
  F32 title_x = menu_bar.x0 + ED_PAD - title_pad;

  ctrl->hovered_menu = ED_Menu_None;
  for (S32 menu_idx = 0; menu_idx < ED_Menu_COUNT; menu_idx += 1) {
    V2S32 dim = f_text_string_dim_px(ed_menu_titles[menu_idx], font->cache, 20);
    F32 title_width = (F32)dim.x + 2*title_pad;

    RectF32 rect = rect_f32(title_x, menu_bar.y0, title_x + title_width, menu_bar.y1);
    ctrl->title_rects[menu_idx] = rect;
    title_x += title_width;

    if (ed_point_in_rect(mx, my, rect)) {
      ctrl->hovered_menu = (ED_Menu)menu_idx;
    }
  }

  if (ctrl->hovered_menu != ED_Menu_None) {
    if (mouse_pressed) {
      if (ctrl->open_menu == ctrl->hovered_menu) {
        ctrl->open_menu = ED_Menu_None;
      }
      else {
        ctrl->open_menu = ctrl->hovered_menu;
      }
    }
    else if (ctrl->open_menu != ED_Menu_None) {
      ctrl->open_menu = ctrl->hovered_menu;
    }
  }

  //
  // Items in the open menu
  //

  ctrl->hovered_item_idx = -1;
  if (ctrl->open_menu != ED_Menu_None) {
    F32 item_width = 260;
    F32 item_height = 30;
    F32 dropdown_pad = 6;

    F32 x = ctrl->title_rects[ctrl->open_menu].x0;
    F32 y = menu_bar.y1 + dropdown_pad;

    for (S32 item_idx = 0; item_idx < ED_MENU_ITEMS_COUNT; item_idx += 1) {
      if (ed_menu_table[item_idx].menu == ctrl->open_menu) {
        RectF32 rect = rect_f32(x + dropdown_pad, y, x + dropdown_pad + item_width, y + item_height);
        ctrl->item_rects[item_idx] = rect;
        y += item_height;

        if (ed_point_in_rect(mx, my, rect)) {
          ctrl->hovered_item_idx = item_idx;
        }
      }
    }
    ctrl->dropdown_rect = rect_f32(x, menu_bar.y1, x + item_width + 2*dropdown_pad, y + dropdown_pad);

    if (mouse_pressed) {
      if (ctrl->hovered_item_idx >= 0) {
        ED_Command command = ed_menu_table[ctrl->hovered_item_idx].command;
        if (ed_command_enabled(command, mode)) {
          result = command;
          ctrl->open_menu = ED_Menu_None;
        }
      }
      else if (ctrl->hovered_menu == ED_Menu_None && !ed_point_in_rect(mx, my, ctrl->dropdown_rect)) {
        ctrl->open_menu = ED_Menu_None;
      }
    }
    if (g_key_pressed(input, G_Key_Esc)) {
      ctrl->open_menu = ED_Menu_None;
    }
  }

  //
  // Shortcuts
  //

  if (result == ED_Command_Null) {
    for (S32 item_idx = 0; item_idx < ED_MENU_ITEMS_COUNT; item_idx += 1) {
      ED_MenuItem *item = &ed_menu_table[item_idx];
      if (item->key != G_Key_Null && g_key_pressed(input, item->key) && ed_command_enabled(item->command, mode)) {
        result = item->command;
        ctrl->open_menu = ED_Menu_None;
        break;
      }
    }
  }

  return result;
}

function void
ed_menu_ctrl_render(R_Context *renderer, R_Font *font, ED_MenuControl *ctrl, ED_Mode mode)
{
  for (S32 menu_idx = 0; menu_idx < ED_Menu_COUNT; menu_idx += 1) {
    RectF32 rect = ctrl->title_rects[menu_idx];
    if (ctrl->open_menu == menu_idx || ctrl->hovered_menu == menu_idx) {
      ed_render_rect(renderer, rect, ED_COLOR_HOVER, 0, 0);
    }
    ed_render_text(renderer, ed_menu_titles[menu_idx], font, 20, rect, ED_TextAlign_Center, ED_COLOR_TEXT_BRIGHT);
  }

  if (ctrl->open_menu != ED_Menu_None) {
    ed_render_rect(renderer, ctrl->dropdown_rect, ED_COLOR_BAR, 4, 0);
    ed_render_rect(renderer, ctrl->dropdown_rect, ED_COLOR_BORDER, 4, 1);

    for (S32 item_idx = 0; item_idx < ED_MENU_ITEMS_COUNT; item_idx += 1) {
      ED_MenuItem *item = &ed_menu_table[item_idx];
      if (item->menu == ctrl->open_menu) {
        RectF32 rect = ctrl->item_rects[item_idx];
        B32 enabled = ed_command_enabled(item->command, mode);

        V4F32 text_color = ED_COLOR_TEXT_DIM;
        if (enabled) {
          text_color = ED_COLOR_TEXT;
          if (ctrl->hovered_item_idx == item_idx) {
            ed_render_rect(renderer, rect, ED_COLOR_HOVER, 3, 0);
          }
        }

        RectF32 text_rect = rect_f32(rect.x0 + 10, rect.y0, rect.x1 - 10, rect.y1);
        ed_render_text(renderer, item->label, font, 16, text_rect, ED_TextAlign_Left, text_color);
        ed_render_text(renderer, item->shortcut, font, 16, text_rect, ED_TextAlign_Right, ED_COLOR_TEXT_DIM);
      }
    }
  }
}

//
// Tilemap growing/shrinking helpers
//

// Adds or removes a row/column. Does nothing if the map would become too large or
// if there is nothing to remove.
function void
ed_tilemap_resize(G_TileMap *map, ED_UndoContext *undo, ED_Command command)
{
  U32 width = map->width;
  U32 height = map->height;

  B32 can_resize = 0;
  switch (command) {
    case ED_Command_ColumnAppendLeft:
    case ED_Command_ColumnAppendRight: {
      can_resize = ((width+1)*height <= G_TILEMAP_TOKENS_MAX);
    }break;
    case ED_Command_RowAppendTop:
    case ED_Command_RowAppendBottom: {
      can_resize = (width*(height+1) <= G_TILEMAP_TOKENS_MAX);
    }break;
    case ED_Command_ColumnRemoveLeft:
    case ED_Command_ColumnRemoveRight:
    case ED_Command_RowRemoveTop:
    case ED_Command_RowRemoveBottom: {
      can_resize = (width*height > 0);
    }break;
  }

  if (can_resize) {
    ed_undo_push(undo, map);

    TempArena scratch = arena_scratch_begin(0,0);
    switch (command) {
      case ED_Command_ColumnAppendLeft: {
        ed_tilemap_column_append_left(scratch.arena, map);
      }break;
      case ED_Command_ColumnAppendRight: {
        ed_tilemap_column_append_right(scratch.arena, map);
      }break;
      case ED_Command_RowAppendTop: {
        ed_tilemap_row_append_top(scratch.arena, map);
      }break;
      case ED_Command_RowAppendBottom: {
        ed_tilemap_row_append_bottom(scratch.arena, map);
      }break;
      case ED_Command_ColumnRemoveLeft: {
        ed_tilemap_column_remove_left(scratch.arena, map);
      }break;
      case ED_Command_ColumnRemoveRight: {
        ed_tilemap_column_remove_right(scratch.arena, map);
      }break;
      case ED_Command_RowRemoveTop: {
        ed_tilemap_row_remove_top(scratch.arena, map);
      }break;
      case ED_Command_RowRemoveBottom: {
        ed_tilemap_row_remove_bottom(scratch.arena, map);
      }break;
    }
    arena_scratch_end(scratch);
  }
}

//
// Tile choice controls
//

function RectF32
ed_choice_rect(ED_ChoiceControl *ctrl, RectF32 palette, S32 choice_idx)
{
  F32 header_height = 50;
  F32 stride = ctrl->cell_size + ctrl->cell_pad;

  F32 x = palette.x0 + ED_PAD + stride*(choice_idx % ctrl->columns_count);
  F32 y = palette.y0 + header_height + stride*(choice_idx / ctrl->columns_count);

  RectF32 result = rect_f32(x, y, x + ctrl->cell_size, y + ctrl->cell_size);
  return result;
}

function void
ed_choice_ctrl_update(ED_ChoiceControl *ctrl, RectF32 palette, G_Input *input)
{
  F32 mx = (F32)input->mouse.x;
  F32 my = (F32)input->mouse.y;

  S32 hovered_choice_idx = -1;
  S32 selected_choice_idx = ctrl->selected_choice_idx;

  for (S32 choice_idx = 0; choice_idx < ED_CHOICES_COUNT; choice_idx += 1) {
    if (ed_point_in_rect(mx, my, ed_choice_rect(ctrl, palette, choice_idx))) {
      hovered_choice_idx = choice_idx;
    }
  }

  if (hovered_choice_idx >= 0) {
    if (g_mouse_pressed(input, G_MouseButton_Left)) {
      selected_choice_idx = hovered_choice_idx;
      ctrl->erase = 0;
    }
  }
  selected_choice_idx += g_key_pressed(input, G_Key_Down);
  selected_choice_idx -= g_key_pressed(input, G_Key_Up);
  selected_choice_idx = Clamp(selected_choice_idx, 0, ED_CHOICES_COUNT-1);

  ctrl->hovered_choice_idx = hovered_choice_idx;
  ctrl->selected_choice_idx = selected_choice_idx;
}

function void
ed_choice_ctrl_render(R_Context *renderer, R_Font *font, G_AssetContext *assets, RectF32 palette, ED_ChoiceControl *ctrl)
{
  ed_render_rect(renderer, palette, ED_COLOR_PANEL, 0, 0);

  RectF32 title_rect = rect_f32(palette.x0 + ED_PAD, palette.y0, palette.x1 - ED_PAD, palette.y0 + ED_BAR_HEIGHT);
  ed_render_text(renderer, S8("Tile Palette"), font, 20, title_rect, ED_TextAlign_Left, ED_COLOR_TEXT_BRIGHT);

  for (S32 choice_idx = 0; choice_idx < ED_CHOICES_COUNT; choice_idx += 1) {
    G_Sprite *sprite = g_assets_get_sprite(assets, ed_choice_table[choice_idx].path);
    RectF32 rect = ed_choice_rect(ctrl, palette, choice_idx);

    V4F32 cell_color = ED_COLOR_CELL;
    if (ctrl->hovered_choice_idx == choice_idx) {
      cell_color = ED_COLOR_HOVER;
    }
    ed_render_rect(renderer, rect, cell_color, 5, 0);
    if (ctrl->selected_choice_idx == choice_idx) {
      ed_render_rect(renderer, rect, ED_COLOR_SELECTED, 5, 1);
    }

    F32 sprite_pad = ctrl->sprite_pad;
    ed_render_sprite(renderer, sprite, rect.x0 + sprite_pad, rect.y0 + sprite_pad, ctrl->cell_size - 2*sprite_pad, v4f32(1,1,1,1));
  }

  if (ctrl->selected_choice_idx >= 0) {
    TempArena scratch = arena_scratch_begin(0,0);
    String8 name = ed_choice_table[ctrl->selected_choice_idx].name;
    String8 str = str8_pushf(scratch.arena, "Selected: %s", name.data);

    RectF32 selected_rect = rect_f32(palette.x0 + ED_PAD, palette.y1 - ED_BAR_HEIGHT, palette.x1 - ED_PAD, palette.y1);
    ed_render_text(renderer, str, font, 16, selected_rect, ED_TextAlign_Left, ED_COLOR_TEXT);
    arena_scratch_end(scratch);
  }
}

//
// Tilemap-editing controls
//

function void
ed_map_ctrl_center(ED_MapControl *ctrl, G_TileMap *map, RectF32 viewport)
{
  F32 total_width  = ctrl->scale * (F32)map->width;
  F32 total_height = ctrl->scale * (F32)map->height;

  // @Note: base position is in pixel coordinates
  ctrl->base_x = viewport.x0 + ((viewport.x1 - viewport.x0) - total_width) * 0.5f;
  ctrl->base_y = viewport.y0 + ((viewport.y1 - viewport.y0) - total_height) * 0.5f;
}

function void
ed_map_ctrl_zoom(ED_MapControl *ctrl, G_TileMap *map, F32 scale_delta)
{
  F32 scale_pre = ctrl->scale;
  F32 scale_post = Max(scale_pre + scale_delta, ED_ZOOM_MIN);
  F32 scale_diff = scale_post - scale_pre;

  // Keep the center of the map in place
  ctrl->scale = scale_post;
  ctrl->base_x -= scale_diff * (F32)map->width * 0.5f;
  ctrl->base_y -= scale_diff * (F32)map->height * 0.5f;
}

function void
ed_map_ctrl_select(ED_MapControl *ctrl, ED_UndoContext *undo, S32 map_idx)
{
  map_idx = Clamp(map_idx, 0, G_MAPS_MAX-1);

  // Undo states don't store which map they belong to
  if (ctrl->current_map_idx != map_idx) {
    ed_undo_clear(undo);
    ctrl->painting = 0;
    ctrl->brushing = 0;
  }
  ctrl->current_map_idx = map_idx;
}

function void
ed_map_ctrl_update(ED_MapControl *ctrl, ED_ChoiceControl *choice_ctrl, G_MapStorage *maps, ED_UndoContext *undo, RectF32 viewport, B32 menu_open, G_Input *input)
{
  G_TileMap *map = ed_map_get(maps, ctrl->current_map_idx);

  V2F32 mouse = {
    (F32)input->mouse.x,
    (F32)input->mouse.y
  };
  B32 mouse_in_viewport = !menu_open && ed_point_in_rect(mouse.x, mouse.y, viewport);

  // Tile selection in map

  ctrl->hovered_tile_idx = -1;
  ctrl->selected_tile_idx = -1;

  F32 scale = ctrl->scale;
  F32 base_x = ctrl->base_x;
  F32 base_y = ctrl->base_y;
  RectF32 map_rect = rect_f32(base_x, base_y, base_x + scale*map->width, base_y + scale*map->height);

  B32 mouse_in_map = mouse_in_viewport && ed_point_in_rect(mouse.x, mouse.y, map_rect);
  if (mouse_in_map) {
    S32 col = (S32)((mouse.x - base_x) / scale);
    S32 row = (S32)((mouse.y - base_y) / scale);
    col = Min(col, (S32)map->width-1);
    row = Min(row, (S32)map->height-1);
    ctrl->hovered_tile_idx = row*map->width + col;
  }

  // @Note: A brush stroke has to begin inside of the viewport, so that clicking on a
  // panel or a menu doesn't paint the tiles underneath it.
  if (!g_mouse_down(input, G_MouseButton_Left)) {
    ctrl->brushing = 0;
    ctrl->painting = 0;
  }
  else if (g_mouse_pressed(input, G_MouseButton_Left) && mouse_in_viewport) {
    ctrl->brushing = 1;
  }

  if (ctrl->brushing) {
    ctrl->selected_tile_idx = ctrl->hovered_tile_idx;
  }

  B32 selection_valid = (ctrl->selected_tile_idx >= 0 && choice_ctrl->selected_choice_idx >= 0);
  if (selection_valid) {
    ED_ChoiceEntry *choice = &ed_choice_table[choice_ctrl->selected_choice_idx];
    if (choice->token & G_TileToken_Player) {
      choice->token = (G_TileToken)((U32)choice->token | (U32)G_TileToken_Exit);
    }

    G_TileToken painted_token = choice->token;
    if (choice_ctrl->erase) {
      painted_token = G_TileToken_Empty;
    }

    // Push a single undo state per brush stroke, before its first change
    G_TileToken *token = &map->tokens[ctrl->selected_tile_idx];
    if (*token != painted_token) {
      if (!ctrl->painting) {
        ed_undo_push(undo, map);
        ctrl->painting = 1;
      }
      *token = painted_token;
    }
  }

  // Draggin'

  if (g_mouse_pressed(input, G_MouseButton_Right) && mouse_in_map) {
    ctrl->dragging = 1;
    ctrl->drag_mouse_start = mouse;
    ctrl->drag_offset_start = v2f32(base_x, base_y);
  }
  if (ctrl->dragging) {
    if (g_mouse_down(input, G_MouseButton_Right)) {
      F32 dx = (mouse.x - ctrl->drag_mouse_start.x);
      F32 dy = (mouse.y - ctrl->drag_mouse_start.y);

      ctrl->base_x = ctrl->drag_offset_start.x + dx;
      ctrl->base_y = ctrl->drag_offset_start.y + dy;
    }
    else {
      ctrl->dragging = 0;
    }
  }
}

function void
ed_map_ctrl_render(R_Context *renderer, G_AssetContext *assets, G_MapStorage *maps, ED_MapControl *ctrl)
{
  G_TileMap *map = ed_map_get(maps, ctrl->current_map_idx);

  S32 map_width = map->width;
  S32 map_height = map->height;
  G_TileToken *tokens = map->tokens;
  S32 token_count = map_width*map_height;

  F32 scale = ctrl->scale;
  F32 base_x = ctrl->base_x;
  F32 base_y = ctrl->base_y;

  F32 spr_x;
  F32 spr_y;
  G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/null.png"));

  // Frame around the map
  if (token_count > 0) {
    F32 pad = 8;
    RectF32 rect = rect_f32(base_x - pad, base_y - pad, base_x + scale*map_width + pad, base_y + scale*map_height + pad);
    ed_render_rect(renderer, rect, ED_COLOR_FRAME, 6, 0);
    ed_render_rect(renderer, rect, ED_COLOR_BORDER, 6, 1);
  }

  #if 0
  // Background tiles
  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    spr_x = base_x + scale * (token_idx % map_width);
    spr_y = base_y + scale * (token_idx / map_width);

    g_render_sprite(renderer, sprite, spr_x, spr_y, scale, G_SpriteRenderFlags_None);
  }
  #endif

  // All other tiles
  F32 tile_gap = 2;
  for (S32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/null.png"));

    spr_x = base_x + scale * (token_idx % map_width);
    spr_y = base_y + scale * (token_idx / map_width);

    G_TileToken token = tokens[token_idx];
    if (token == G_TileToken_Empty) {
      sprite = g_assets_get_sprite(assets, S8("sprites/empty.png"));
    }
    if (token & G_TileToken_Dirt) {
      sprite = g_assets_get_sprite(assets, S8("sprites/dirt.png"));
    }
    if (token & G_TileToken_StoneT0) {
      sprite = g_assets_get_sprite(assets, S8("sprites/stone_t0.png"));
    }
    if (token & G_TileToken_StoneT1) {
      sprite = g_assets_get_sprite(assets, S8("sprites/stone_t1.png"));
    }
    if (token & G_TileToken_OreT0) {
      sprite = g_assets_get_sprite(assets, S8("sprites/ore_t0.png"));
    }
    if (token & G_TileToken_OreT1) {
      sprite = g_assets_get_sprite(assets, S8("sprites/ore_t1.png"));
    }
    if (token & G_TileToken_OreT2) {
      sprite = g_assets_get_sprite(assets, S8("sprites/ore_t2.png"));
    }
    if (token & G_TileToken_Bedrock) {
      sprite = g_assets_get_sprite(assets, S8("sprites/bedrock.png"));
    }
    if (token & G_TileToken_EnemyGround) {
      sprite = g_assets_get_sprite(assets, S8("sprites/enemy_ground.png"));
    }
    if (token & G_TileToken_EnemyAir) {
      sprite = g_assets_get_sprite(assets, S8("sprites/enemy_air.png"));
    }
    if (token & G_TileToken_BoulderSmall) {
      sprite = g_assets_get_sprite(assets, S8("sprites/boulder_small.png"));
    }
    if (token & G_TileToken_BoulderLarge) {
      sprite = g_assets_get_sprite(assets, S8("sprites/boulder_large.png"));
    }
    if (token & G_TileToken_Lava) {
      sprite = g_assets_get_sprite(assets, S8("sprites/lava.png"));
    }
    if (token & G_TileToken_Ladder) {
      sprite = g_assets_get_sprite(assets, S8("sprites/ladder.png"));
    }
    if (token & G_TileToken_Resource) {
      sprite = g_assets_get_sprite(assets, S8("sprites/resource.png"));
    }
    if (token & G_TileToken_Player) {
      sprite = g_assets_get_sprite(assets, S8("sprites/player.png"));
    }

    V4F32 col = v4f32(1,1,1,1);
    if (ctrl->hovered_tile_idx == token_idx) {
      col = v4f32(0.88f,0.88f,0.88f,1.f);
    }
    ed_render_sprite(renderer, sprite, spr_x + tile_gap*0.5f, spr_y + tile_gap*0.5f, scale - tile_gap, col);
  }

}

//
// Miscellaneous helpers
//

function G_TileMap *
ed_map_get(G_MapStorage *maps, S32 map_idx)
{
  return &maps->maps[map_idx];
}

function U32
ed_codepoint_from_key(G_Key key)
{
  U32 codepoint = 0;

  if ((key >= G_Key_0) && (key <= G_Key_9)) {
    U32 delta = (U32)(key - G_Key_0);
    codepoint = '0' + delta;
  }
  else {
    switch (key) {
      case G_Key_Q: {
        codepoint = 'Q';
      }break;
      case G_Key_W: {
        codepoint = 'W';
      }break;
      case G_Key_E: {
        codepoint = 'E';
      }break;
      case G_Key_R: {
        codepoint = 'R';
      }break;
      case G_Key_A: {
        codepoint = 'A';
      }break;
    }
  }

  return codepoint;
}

// Compares only what gets written to disk, since undoing a resize can leave unused
// tokens behind.
function B32
ed_maps_changed(G_MapStorage *maps, G_MapStorage *saved_maps)
{
  B32 result = (maps->count != saved_maps->count);

  for (U32 map_idx = 0; map_idx < maps->count && !result; map_idx += 1) {
    G_TileMap *a = &maps->maps[map_idx];
    G_TileMap *b = &saved_maps->maps[map_idx];

    if (a->width != b->width || a->height != b->height || a->flags != b->flags ||
        a->level_select_offset.x != b->level_select_offset.x ||
        a->level_select_offset.y != b->level_select_offset.y) {
      result = 1;
    }
    else {
      U32 tokens_count = a->width * a->height;
      for (U32 token_idx = 0; token_idx < tokens_count; token_idx += 1) {
        if (a->tokens[token_idx] != b->tokens[token_idx]) {
          result = 1;
          break;
        }
      }
    }
  }

  return result;
}

function B32
ed_point_in_rect(F32 x, F32 y, RectF32 rect)
{
  B32 result = (x >= rect.x0) && (y >= rect.y0) && (x < rect.x1) && (y < rect.y1);
  return result;
}

//
// Rendering
//

function void
ed_render_sprite(R_Context *renderer, G_Sprite *sprite, F32 x, F32 y, F32 scale, V4F32 color)
{
  if (sprite) {
    R_Quad quad = {0};

    quad.rect = {x, y, x + scale, y + scale};
    quad.uv_rect = sprite->uv_rect;

    quad.colors[0] = color;
    quad.colors[1] = color;
    quad.colors[2] = color;
    quad.colors[3] = color;

    r_quad(renderer, &quad, sprite->texture);
  }
}

// @Note: A border_thickness of 0 draws a filled rectangle.
function void
ed_render_rect(R_Context *renderer, RectF32 rect, V4F32 color, F32 radius, F32 border_thickness)
{
  R_Quad quad = {0};

  quad.rect = rect;
  quad.uv_rect = rect_f32(0,0,1,1);
  quad.corner_softness = 0.3f;
  quad.radius = radius;
  quad.border_thickness = border_thickness;

  // @Note: The shader multiplies the horizontal colors (0, 1) with the vertical
  // colors (2, 3), so one pair is left white to get the exact color.
  V4F32 white = v4f32(1,1,1,1);
  quad.colors[0] = color;
  quad.colors[1] = color;
  quad.colors[2] = white;
  quad.colors[3] = white;

  r_quad(renderer, &quad, 0);
}

// Renders a line of text that's vertically centered in a rectangle
function void
ed_render_text(R_Context *renderer, String8 text, R_Font *font, F32 pt, RectF32 rect, ED_TextAlign align, V4F32 color)
{
  V2S32 dim = f_text_string_dim_px(text, font->cache, pt);

  F32 x = rect.x0;
  F32 y = rect.y0 + ((rect.y1 - rect.y0) - (F32)dim.y) * 0.5f;
  switch (align) {
    case ED_TextAlign_Center: {
      x = rect.x0 + ((rect.x1 - rect.x0) - (F32)dim.x) * 0.5f;
    }break;
    case ED_TextAlign_Right: {
      x = rect.x1 - (F32)dim.x;
    }break;
  }

  // @Note: Glyphs are only crisp on whole pixels
  r_text(renderer, text, font, pt, v2f32((F32)(S32)x, (F32)(S32)y), color, 0);
}
