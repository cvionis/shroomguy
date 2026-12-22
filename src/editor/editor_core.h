#pragma once

#define ED_DEFAULT_MAPS_PATH S8("../data/maps/default.maps")
#define ED_DEFAULT_MAPS_NAME S8("default.maps")
#define ED_CHOICES_COUNT 12
#define ED_MENU_ITEMS_COUNT 20

#define ED_SPRITE_SIZE 16.f // Size of a tile's sprite in pixels; 100% zoom
#define ED_ZOOM_STEP 8.f
#define ED_ZOOM_MIN 8.f

#define ED_BAR_HEIGHT 40.f
#define ED_PALETTE_WIDTH 300.f
#define ED_PAD 14.f

//
// Colors
//

#define ED_COLOR_BAR      v4f32(0.129f,0.141f,0.161f,1.f)
#define ED_COLOR_VIEWPORT v4f32(0.165f,0.176f,0.196f,1.f)
#define ED_COLOR_PANEL    v4f32(0.106f,0.118f,0.133f,1.f)
#define ED_COLOR_CELL     v4f32(0.188f,0.204f,0.227f,1.f)
#define ED_COLOR_HOVER    v4f32(0.247f,0.267f,0.298f,1.f)
#define ED_COLOR_FRAME    v4f32(0.259f,0.263f,0.286f,1.f)
#define ED_COLOR_BORDER   v4f32(0.420f,0.427f,0.451f,1.f)
#define ED_COLOR_SELECTED v4f32(0.902f,0.647f,0.357f,1.f)

// @Note: r_text() sets all four quad colors, which the shader multiplies together
// in pairs. Text therefore appears darker on screen than the colors given here.
#define ED_COLOR_TEXT        v4f32(0.88f,0.89f,0.91f,1.f)
#define ED_COLOR_TEXT_BRIGHT v4f32(0.97f,0.97f,0.98f,1.f)
#define ED_COLOR_TEXT_DIM    v4f32(0.65f,0.66f,0.69f,1.f)

enum ED_Mode {
  ED_Mode_Level,
  ED_Mode_LevelSelect,
};

//
// Layout
//

struct ED_Layout {
  RectF32 menu_bar;
  RectF32 viewport;
  RectF32 palette;
  RectF32 status_bar;
};

function ED_Layout ed_layout_make(RectU32 client_rect, F32 palette_width);

//
// Undo system
//

struct ED_UndoNode {
  ED_UndoNode *stack_next;
  ED_UndoNode *free_next;

  G_TileToken tokens[G_TILEMAP_TOKENS_MAX];
  S32 width;
  S32 height;
};

struct ED_UndoContext {
  Arena *arena;

  ED_UndoNode *first; // Most recent undo state
  ED_UndoNode *last;  // Least recent undo state
  S32 count;

  ED_UndoNode *free;
};

function ED_UndoContext ed_undo_make(void);
function void ed_undo_release(ED_UndoContext *undo);
function void ed_undo_clear(ED_UndoContext *undo);
function void ed_undo_push(ED_UndoContext *undo, G_TileMap *map);
function void ed_undo_pop(ED_UndoContext *undo, G_TileMap *map);

//
// Commands and menus
//

enum ED_Command {
  ED_Command_Null,

  ED_Command_Save,
  ED_Command_Exit,

  ED_Command_Undo,
  ED_Command_ToggleErase,
  ED_Command_ClearMap,

  ED_Command_ZoomIn,
  ED_Command_ZoomOut,
  ED_Command_CenterMap,
  ED_Command_TogglePalette,
  ED_Command_LevelSelect,

  ED_Command_PreviousMap,
  ED_Command_NextMap,
  ED_Command_ColumnAppendLeft,
  ED_Command_ColumnAppendRight,
  ED_Command_RowAppendTop,
  ED_Command_RowAppendBottom,
  ED_Command_ColumnRemoveLeft,
  ED_Command_ColumnRemoveRight,
  ED_Command_RowRemoveTop,
  ED_Command_RowRemoveBottom,
};

enum ED_Menu {
  ED_Menu_None = -1,
  ED_Menu_File,
  ED_Menu_Edit,
  ED_Menu_View,
  ED_Menu_Level,
  ED_Menu_COUNT,
};

struct ED_MenuItem {
  ED_Menu menu;
  String8 label;
  String8 shortcut;
  G_Key key;
  ED_Command command;
};

global String8 ed_menu_titles[ED_Menu_COUNT] = {
  S8("FILE"),
  S8("EDIT"),
  S8("VIEW"),
  S8("LEVEL"),
};

// @Note: Items of the same menu are displayed in the order they're listed here.
global ED_MenuItem ed_menu_table[ED_MENU_ITEMS_COUNT] = {
  { ED_Menu_File, S8("Save"), S8("F12"), G_Key_F12, ED_Command_Save },
  { ED_Menu_File, S8("Exit"), S8(""), G_Key_Null, ED_Command_Exit },

  { ED_Menu_Edit, S8("Undo"), S8("Z"), G_Key_Z, ED_Command_Undo },
  { ED_Menu_Edit, S8("Toggle Erase"), S8("E"), G_Key_E, ED_Command_ToggleErase },
  { ED_Menu_Edit, S8("Clear Map"), S8("F8"), G_Key_F8, ED_Command_ClearMap },

  { ED_Menu_View, S8("Zoom In"), S8("="), G_Key_Equal, ED_Command_ZoomIn },
  { ED_Menu_View, S8("Zoom Out"), S8("-"), G_Key_Minus, ED_Command_ZoomOut },
  { ED_Menu_View, S8("Center Map"), S8(""), G_Key_Null, ED_Command_CenterMap },
  { ED_Menu_View, S8("Toggle Palette"), S8("F1"), G_Key_F1, ED_Command_TogglePalette },
  { ED_Menu_View, S8("Level Select"), S8("F3"), G_Key_F3, ED_Command_LevelSelect },

  { ED_Menu_Level, S8("Previous Map"), S8("Left"), G_Key_Left, ED_Command_PreviousMap },
  { ED_Menu_Level, S8("Next Map"), S8("Right"), G_Key_Right, ED_Command_NextMap },
  { ED_Menu_Level, S8("Add Left Column"), S8(""), G_Key_Null, ED_Command_ColumnAppendLeft },
  { ED_Menu_Level, S8("Add Right Column"), S8(""), G_Key_Null, ED_Command_ColumnAppendRight },
  { ED_Menu_Level, S8("Add Top Row"), S8(""), G_Key_Null, ED_Command_RowAppendTop },
  { ED_Menu_Level, S8("Add Bottom Row"), S8(""), G_Key_Null, ED_Command_RowAppendBottom },
  { ED_Menu_Level, S8("Remove Left Column"), S8(""), G_Key_Null, ED_Command_ColumnRemoveLeft },
  { ED_Menu_Level, S8("Remove Right Column"), S8(""), G_Key_Null, ED_Command_ColumnRemoveRight },
  { ED_Menu_Level, S8("Remove Top Row"), S8(""), G_Key_Null, ED_Command_RowRemoveTop },
  { ED_Menu_Level, S8("Remove Bottom Row"), S8(""), G_Key_Null, ED_Command_RowRemoveBottom },
};

struct ED_MenuControl {
  ED_Menu open_menu = ED_Menu_None;
  ED_Menu hovered_menu = ED_Menu_None;
  S32 hovered_item_idx = -1;

  RectF32 title_rects[ED_Menu_COUNT];
  RectF32 item_rects[ED_MENU_ITEMS_COUNT]; // Only valid for items of the open menu
  RectF32 dropdown_rect;
};

function B32 ed_command_enabled(ED_Command command, ED_Mode mode);
function ED_Command ed_menu_ctrl_update(ED_MenuControl *ctrl, ED_Mode mode, RectF32 menu_bar, R_Font *font, G_Input *input);
function void ed_menu_ctrl_render(R_Context *renderer, R_Font *font, ED_MenuControl *ctrl, ED_Mode mode);

//
// Tile choice controls
//

struct ED_ChoiceControl {
  F32 cell_size;
  F32 cell_pad;
  F32 sprite_pad;
  S32 columns_count;

  S32 hovered_choice_idx = -1;
  S32 selected_choice_idx = -1;

  // Amount of the palette that's visible, in pixels
  F32 visible_width;
  G_TransitionF32 visible_width_transition;
  B32 hidden;

  B32 erase;
};

struct ED_ChoiceEntry {
  String8 name;
  String8 path;
  G_TileToken token;
};

global ED_ChoiceEntry ed_choice_table[ED_CHOICES_COUNT] = {
  { S8("Dirt"), S8("sprites/dirt.png"), G_TileToken_Dirt },
  { S8("Stone"), S8("sprites/stone_t1.png"), G_TileToken_StoneT1 },
  { S8("Ore"), S8("sprites/ore_t2.png"), G_TileToken_OreT2 },
  { S8("Bedrock"), S8("sprites/bedrock.png"), G_TileToken_Bedrock },
  { S8("Lava"), S8("sprites/lava.png"), G_TileToken_Lava },
  { S8("Small Boulder"), S8("sprites/boulder_small.png"), G_TileToken_BoulderSmall },
  { S8("Large Boulder"), S8("sprites/boulder_large.png"), G_TileToken_BoulderLarge },
  { S8("Ladder"), S8("sprites/ladder.png"), G_TileToken_Ladder },
  { S8("Resource"), S8("sprites/resource.png"), G_TileToken_Resource },
  { S8("Player"), S8("sprites/player.png"), G_TileToken_Player },
  { S8("Ground Enemy"), S8("sprites/enemy_ground.png"), G_TileToken_EnemyGround },
  { S8("Air Enemy"), S8("sprites/enemy_air.png"), G_TileToken_EnemyAir },
};

function RectF32 ed_choice_rect(ED_ChoiceControl *ctrl, RectF32 palette, S32 choice_idx);
function void ed_choice_ctrl_update(ED_ChoiceControl *ctrl, RectF32 palette, G_Input *input);
function void ed_choice_ctrl_render(R_Context *renderer, R_Font *font, G_AssetContext *assets, RectF32 palette, ED_ChoiceControl *ctrl);

//
// Tilemap-editing controls
//

struct ED_MapControl {
  F32 base_x;
  F32 base_y;
  F32 scale;

  S32 current_map_idx;
  S32 hovered_tile_idx = -1;
  S32 selected_tile_idx = -1;

  B32 brushing; // Set while the left mouse button is held after being pressed in the viewport
  B32 painting; // Set once the current brush stroke has changed a tile

  B32 dragging;
  V2F32 drag_mouse_start;
  V2F32 drag_offset_start; // Level pos on screen
};

function void ed_map_ctrl_center(ED_MapControl *ctrl, G_TileMap *map, RectF32 viewport);
function void ed_map_ctrl_zoom(ED_MapControl *ctrl, G_TileMap *map, F32 scale_delta);
function void ed_map_ctrl_select(ED_MapControl *ctrl, ED_UndoContext *undo, S32 map_idx);
function void ed_map_ctrl_update(ED_MapControl *ctrl, ED_ChoiceControl *choice_ctrl, G_MapStorage *maps, ED_UndoContext *undo, RectF32 viewport, B32 menu_open, G_Input *input);
function void ed_map_ctrl_render(R_Context *renderer, G_AssetContext *assets, G_MapStorage *maps, ED_MapControl *ctrl);

//
// Tilemap growing/shrinking helpers
//

function void ed_tilemap_resize(G_TileMap *map, ED_UndoContext *undo, ED_Command command);
function void ed_tilemap_column_append_left(Arena *arena, G_TileMap *map);
function void ed_tilemap_column_append_right(Arena *arena, G_TileMap *map);
function void ed_tilemap_column_remove_left(Arena *arena, G_TileMap *map);
function void ed_tilemap_column_remove_right(Arena *arena, G_TileMap *map);
function void ed_tilemap_row_append_top(Arena *arena, G_TileMap *map);
function void ed_tilemap_row_append_bottom(Arena *arena, G_TileMap *map);
function void ed_tilemap_row_remove_top(Arena *arena, G_TileMap *map);
function void ed_tilemap_row_remove_bottom(Arena *arena, G_TileMap *map);

//
// Rendering
//

enum ED_TextAlign {
  ED_TextAlign_Left,
  ED_TextAlign_Center,
  ED_TextAlign_Right,
};

function void ed_render_rect(R_Context *renderer, RectF32 rect, V4F32 color, F32 radius, F32 border_thickness);
function void ed_render_text(R_Context *renderer, String8 text, R_Font *font, F32 pt, RectF32 rect, ED_TextAlign align, V4F32 color);
function void ed_render_sprite(R_Context *renderer, G_Sprite *sprite, F32 x, F32 y, F32 scale, V4F32 color);

//
// Miscellaneous helpers
//

function G_TileMap *ed_map_get(G_MapStorage *maps, S32 map_idx);
function U32 ed_codepoint_from_key(G_Key key);
function B32 ed_maps_changed(G_MapStorage *maps, G_MapStorage *saved_maps);
function B32 ed_point_in_rect(F32 x, F32 y, RectF32 rect);
