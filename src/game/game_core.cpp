//
// Input
//

function void
g_get_input(OS_Handle window, G_Input *input, OS_EventList *events)
{
  for (S32 i = 0; i < G_MouseButton_COUNT; i += 1) {
    input->mouse.prev_buttons[i] = input->mouse.buttons[i];
  }
  for (S32 i = 0; i < G_Key_COUNT; i += 1) {
    input->prev_keys[i] = input->keys[i];
  }

  for (OS_Event *e = events->first; e != 0; e = e->next) {
    G_Key slot = G_Key_Null;
    G_MouseButton mouse_slot = G_MouseButton_Null;

    switch (e->key) {
      case OS_Key_Esc:   { slot = G_Key_Esc;   }break;
      case OS_Key_Space: { slot = G_Key_Space; }break;
      case OS_Key_Enter: { slot = G_Key_Enter; }break;
      case OS_Key_Up:    { slot = G_Key_Up;    }break;
      case OS_Key_Down:  { slot = G_Key_Down;  }break;
      case OS_Key_Left:  { slot = G_Key_Left;  }break;
      case OS_Key_Right: { slot = G_Key_Right; }break;
      case OS_Key_W:     { slot = G_Key_W;     }break;
      case OS_Key_A:     { slot = G_Key_A;     }break;
      case OS_Key_S:     { slot = G_Key_S;     }break;
      case OS_Key_D:     { slot = G_Key_D;     }break;
      case OS_Key_Q:     { slot = G_Key_Q;     }break;
      case OS_Key_E:     { slot = G_Key_E;     }break;
      case OS_Key_R:     { slot = G_Key_R;     }break;
      case OS_Key_Z:     { slot = G_Key_Z;     }break;
      case OS_Key_0:     { slot = G_Key_0;     }break;
      case OS_Key_1:     { slot = G_Key_1;     }break;
      case OS_Key_2:     { slot = G_Key_2;     }break;
      case OS_Key_3:     { slot = G_Key_3;     }break;
      case OS_Key_4:     { slot = G_Key_4;     }break;
      case OS_Key_5:     { slot = G_Key_5;     }break;
      case OS_Key_6:     { slot = G_Key_6;     }break;
      case OS_Key_7:     { slot = G_Key_7;     }break;
      case OS_Key_8:     { slot = G_Key_8;     }break;
      case OS_Key_9:     { slot = G_Key_9;     }break;
      case OS_Key_F1:    { slot = G_Key_F1;    }break;
      case OS_Key_F2:    { slot = G_Key_F2;    }break;
      case OS_Key_F3:    { slot = G_Key_F3;    }break;
      case OS_Key_F4:    { slot = G_Key_F4;    }break;
      case OS_Key_F5:    { slot = G_Key_F5;    }break;
      case OS_Key_F6:    { slot = G_Key_F6;    }break;
      case OS_Key_F7:    { slot = G_Key_F7;    }break;
      case OS_Key_F8:    { slot = G_Key_F8;    }break;
      case OS_Key_F9:    { slot = G_Key_F9;    }break;
      case OS_Key_F10:   { slot = G_Key_F10;   }break;
      case OS_Key_F11:   { slot = G_Key_F11;   }break;
      case OS_Key_F12:   { slot = G_Key_F12;   }break;
      case OS_Key_Minus: { slot = G_Key_Minus; }break;
      case OS_Key_Equal:  { slot = G_Key_Equal;  }break;

      case OS_Key_MouseLeft:   { mouse_slot = G_MouseButton_Left;   }break;
      case OS_Key_MouseMiddle: { mouse_slot = G_MouseButton_Middle; }break;
      case OS_Key_MouseRight:  { mouse_slot = G_MouseButton_Right;  }break;
    }

    switch (e->kind) {
      case OS_EventKind_KeyPress:   { input->keys[slot] = 1; }break;
      case OS_EventKind_KeyRelease: { input->keys[slot] = 0; }break;

      case OS_EventKind_MousePress:   { input->mouse.buttons[mouse_slot] = 1; }break;
      case OS_EventKind_MouseRelease: { input->mouse.buttons[mouse_slot] = 0; }break;
    }
  }

  V2S32 mouse_pos = os_window_cursor_pos(window);
  input->mouse.x = mouse_pos.x;
  input->mouse.y = mouse_pos.y;
}

#if 0
// @Todo: Implement this similarly to mouse pressed/down
function B32
g_key_pressed(G_Input *input, G_Key key)
{
  B32 result = input->keys[key];
  input->keys[key] = 0;
  return result;
}

function B32
g_key_down(G_Input *input, G_Key key)
{
  return input->keys[key];
}
#endif

function B32
g_key_pressed(G_Input *input, G_Key key)
{
  return (input->keys[key] && !input->prev_keys[key]);
}

function B32
g_key_down(G_Input *input, G_Key key)
{
  return input->keys[key];
}

function B32
g_mouse_pressed(G_Input *input, G_MouseButton btn)
{
  return (input->mouse.buttons[btn] && !input->mouse.prev_buttons[btn]);
}

function B32
g_mouse_down(G_Input *input, G_MouseButton btn)
{
  return input->mouse.buttons[btn];
}

//
// Transitions
//

function void
g_transition_f32_start(G_TransitionF32 *tr, F32 src, F32 dst, F32 speed, G_TransitionCurve curve)
{
  tr->src = src;
  tr->dst = dst;
  tr->speed = speed;
  tr->curve = curve;

  tr->active = 1;
  tr->t = 0;
}

function B32
g_transition_f32_update(G_TransitionF32 *tr, F32 *out, F32 delta_time)
{
  B32 finished = 0;

  tr->t += tr->speed * delta_time;

  if (tr->active) {
    F32 clamped_t = Min(tr->t, 1);
    if (clamped_t >= 1) {
      tr->active = 0;
      finished = 1;
    }

    F32 eased_t = clamped_t;
    switch (tr->curve) {
      case G_TransitionCurve_ExponentialEaseIn: {
        eased_t = ease_expo_in(clamped_t);
      }break;
      case G_TransitionCurve_QuinticEaseInOut: {
        eased_t = ease_quintic_inout(clamped_t);
      }break;
      case G_TransitionCurve_Bump: {
        eased_t = sinf32(PI_F32 * clamped_t);
      }break;
    }

    *out = lerpf32(tr->src, tr->dst, eased_t);
  }

  return finished;
}

function void
g_transition_v2f32_start(G_TransitionV2F32 *tr, V2F32 src, V2F32 dst, F32 speed, G_TransitionCurve curve)
{
  tr->src = src;
  tr->dst = dst;
  tr->speed = speed;
  tr->curve = curve;

  tr->active = 1;
  tr->t = 0;
}

// @Todo: Should probably set output to exact destination value when finished
// to avoid fp precision issues
function B32
g_transition_v2f32_update(G_TransitionV2F32 *tr, V2F32 *out, F32 delta_time)
{
  B32 finished = 0;

  tr->t += tr->speed * delta_time;

  if (tr->active) {
    F32 clamped_t = Min(tr->t, 1);
    if (clamped_t >= 1) {
      tr->active = 0;
      finished = 1;
      *out = tr->dst;
    }

    if (!finished) {
      F32 eased_t = clamped_t;
      switch (tr->curve) {
        case G_TransitionCurve_ExponentialEaseIn: {
          eased_t = ease_expo_in(clamped_t);
        }break;
        case G_TransitionCurve_QuinticEaseInOut: {
          eased_t = ease_quintic_inout(clamped_t);
        }break;
        case G_TransitionCurve_Bump: {
          eased_t = sinf32(PI_F32 * clamped_t);
        }break;
      }
      *out = v2f32_lerp(tr->src, tr->dst, eased_t);
    }
  }

  return finished;
}

//
// Resources
//

function void
g_rsrc_init(G_ResourceContext *ctx, S32 rsrc_max, S32 ores_max)
{
  ctx->rsrc_max = rsrc_max;
  ctx->state.rsrc_count = rsrc_max;

  ctx->ores_max = ores_max;
  ctx->state.ores_count = 0;
}

function S32
g_rsrc_get_rsrc_count(G_ResourceContext *ctx)
{
  return ctx->state.rsrc_count;
}

function S32
g_rsrc_get_ores_count(G_ResourceContext *ctx)
{
  return ctx->state.ores_count;
}

function void
g_rsrc_change(G_ResourceContext *ctx, S32 rsrc_delta, S32 ores_delta)
{
  S32 rsrc_count = ctx->state.rsrc_count;
  rsrc_count += rsrc_delta;
  rsrc_count = Clamp(rsrc_count, 0, ctx->rsrc_max);
  ctx->state.rsrc_count = rsrc_count;

  S32 ores_count = ctx->state.ores_count;
  ores_count += ores_delta;
  ores_count = Clamp(ores_count, 0, ctx->ores_max);
  ctx->state.ores_count = ores_count;
}

//
// Undo System
//

function G_UndoContext
g_undo_make(void)
{
  G_UndoContext undo = {0};

  Arena *arena = arena_alloc_default();
  undo.arena = arena;

  return undo;
}

function void
g_undo_release(G_UndoContext *undo)
{
  arena_release(undo->arena);
}

function void
g_undo_clear(G_UndoContext *undo)
{
  arena_clear(undo->arena);
  undo->first = 0;
  undo->last = 0;
  undo->free = 0;
  undo->count = 0;
}

function void
g_undo_push(G_UndoContext *undo, G_Level *level, G_ResourceState *rsrc)
{
  G_TileMap *map = level->map;

  G_UndoNode *n = undo->free;
  SLLStackPopN(undo->free, free_next);
  if (!n) {
    n = ArenaPushStruct(undo->arena, G_UndoNode);
  }

  U32 tiles_size = map->width * map->height * sizeof(G_TileToken);
  MemoryCopy(n->tokens, map->tokens, tiles_size);
  MemoryCopyStruct(&n->level, level);
  MemoryCopyStruct(&n->rsrc, rsrc);

  SLLQueuePushFrontN(undo->first, undo->last, n, stack_next);
  undo->count += 1;
}

// Removes the most recent undo state without restoring it
function void
g_undo_discard(G_UndoContext *undo)
{
  G_UndoNode *n = undo->first;
  if (n) {
    SLLQueuePopN(undo->first, undo->last, stack_next);
    SLLStackPushN(undo->free, n, free_next);
    undo->count -= 1;
  }
}

// @Note: The undo context must be cleared whenever the level's map changes, since
// the saved level points to the map that was active when it was pushed.
function void
g_undo_restore(G_UndoNode *n, G_Level *level, G_ResourceState *rsrc)
{
  G_TileMap *map = level->map;

  U32 tiles_size = map->width * map->height * sizeof(G_TileToken);
  MemoryCopy(map->tokens, n->tokens, tiles_size);
  MemoryCopyStruct(level, &n->level);
  MemoryCopyStruct(rsrc, &n->rsrc);
}

function void
g_undo_pop(G_UndoContext *undo, G_Level *level, G_ResourceState *rsrc)
{
  G_UndoNode *n = undo->first;
  if (n) {
    g_undo_restore(n, level, rsrc);
    g_undo_discard(undo);
  }
}

function void
g_undo_restart(G_UndoContext *undo, G_Level *level, G_ResourceState *rsrc)
{
  G_UndoNode *n = undo->last;
  if (n) {
    g_undo_restore(n, level, rsrc);
    g_undo_clear(undo);
  }
}

//
// Tilemaps
//

function G_Entity
g_player_from_tilemap(G_TileMap *map)
{
  G_Entity player = {0};

  G_TileToken *tokens = map->tokens;
  U32 map_width = map->width;
  U32 map_height = map->height;
  U32 token_count = map_width * map_height;

  // @Note: This function assumes the level will only have one player.
  // This should be checked when reading a tilemap from disk, not here.
  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    F32 px = (F32)(token_idx % map_width);
    F32 py = (F32)(token_idx / map_width);

    G_TileToken t = tokens[token_idx];
    if (t & G_TileToken_Player) {
      MemoryZeroStruct(&player.move);
      player.pos = v2f32(px, py);
      player.health = 1;
      player.tilemap_idx = token_idx;
    }
  }

  return player;
}

function U32
g_ground_enemies_from_tilemap(G_Entity *enemies, G_TileMap *map)
{
  G_TileToken *tokens = map->tokens;
  U32 map_width = map->width;
  U32 map_height = map->height;
  U32 token_count = map_width * map_height;

  U32 enemies_count = 0;

  // @Note: This function assumes the level will have <= G_LEVEL__ENEMIES_MAX
  // ground enemies. This should be checked when reading a tilemap from disk, not here.
  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    F32 px = (F32)(token_idx % map_width);
    F32 py = (F32)(token_idx / map_width);

    G_TileToken t = tokens[token_idx];
    if (t & G_TileToken_EnemyGround) {
      G_Entity *ent = enemies + enemies_count;
      MemoryZeroStruct(&ent->move);
      ent->pos = v2f32(px, py);
      ent->health = G_GROUND_ENEMY_HEALTH_MAX;
      ent->tilemap_idx = token_idx;
      enemies_count += 1;
    }
  }

  return enemies_count;
}

function U32
g_air_enemies_from_tilemap(G_Entity *enemies, G_TileMap *map)
{
  G_TileToken *tokens = map->tokens;
  U32 map_width = map->width;
  U32 map_height = map->height;
  U32 token_count = map_width * map_height;

  U32 enemies_count = 0;

  // @Note: This function assumes the level will have <= G_LEVEL__ENEMIES_MAX
  // air enemies. This should be checked when reading a tilemap from disk, not here.
  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    F32 px = (F32)(token_idx % map_width);
    F32 py = (F32)(token_idx / map_width);

    G_TileToken t = tokens[token_idx];
    if (t & G_TileToken_EnemyAir) {
      G_Entity *ent = enemies + enemies_count;
      MemoryZeroStruct(&ent->move);
      ent->pos = v2f32(px, py);
      ent->health = G_AIR_ENEMY_HEALTH_MAX;
      ent->tilemap_idx = token_idx;
      enemies_count += 1;
    }
  }

  return enemies_count;
}

function U32
g_ore_count_from_tilemap(G_TileMap *map)
{
  G_TileToken *tokens = map->tokens;
  U32 token_count = map->width * map->height;

  U32 ore_count = 0;

  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    G_TileToken t = tokens[token_idx];
    if (t & G_TileToken_OreT2) {
      ore_count += 1;
    }
  }

  return ore_count;
}

function G_LevelBoulderInfo
g_boulders_from_tilemap(G_Entity *small_boulders, G_Entity *large_boulders, G_TileMap *map)
{
  G_LevelBoulderInfo result = {0};

  G_TileToken *tokens = map->tokens;
  U32 map_width = map->width;
  U32 map_height = map->height;
  U32 token_count = map_width * map_height;

  U32 small_count = 0;
  U32 large_count = 0;

  // @Note: This function assumes the level will have <= G_LEVEL_BOULDERS_MAX
  // count of small and large boulders. This should be checked when reading a tilemap
  // from disk, not here.
  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    F32 px = (F32)(token_idx % map_width);
    F32 py = (F32)(token_idx / map_width);

    G_TileToken t = tokens[token_idx];
    if (t & G_TileToken_BoulderSmall) {
      G_Entity *ent = small_boulders + small_count;
      MemoryZeroStruct(&ent->move);
      ent->pos = v2f32(px, py);
      ent->tilemap_idx = token_idx;
      small_count += 1;
    }
    else if (t & G_TileToken_BoulderLarge) {
      G_Entity *ent = large_boulders + large_count;
      MemoryZeroStruct(&ent->move);
      ent->pos = v2f32(px, py);
      ent->tilemap_idx = token_idx;
      large_count += 1;
    }
  }

  result.small_count = small_count;
  result.large_count = large_count;
  return result;
}

function U32
g_rsrc_tiles_from_tilemap(G_Entity *rsrc_tiles, G_TileMap *map)
{
  G_TileToken *tokens = map->tokens;
  U32 map_width = map->width;
  U32 map_height = map->height;
  U32 token_count = map_width * map_height;

  U32 rsrc_tiles_count = 0;

  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    F32 px = (F32)(token_idx % map_width);
    F32 py = (F32)(token_idx / map_width);

    G_TileToken t = tokens[token_idx];
    if (t & G_TileToken_Resource) {
      G_Entity *ent = rsrc_tiles + rsrc_tiles_count;
      MemoryZeroStruct(&ent->move);
      ent->pos = v2f32(px, py);
      ent->health = 1;
      ent->tilemap_idx = token_idx;
      rsrc_tiles_count += 1;
    }
  }

  return rsrc_tiles_count;
}

function U32
g_ladders_from_tilemap(G_Entity *ladders, G_TileMap *map)
{
  G_TileToken *tokens = map->tokens;
  U32 map_width = map->width;
  U32 map_height = map->height;
  U32 token_count = map_width * map_height;

  U32 ladders_count = 0;

  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    F32 px = (F32)(token_idx % map_width);
    F32 py = (F32)(token_idx / map_width);

    G_TileToken t = tokens[token_idx];
    if (t & G_TileToken_Ladder) {
      G_Entity *ent = ladders + ladders_count;
      MemoryZeroStruct(&ent->move);
      ent->pos = v2f32(px, py);
      ent->health = 1;
      ent->tilemap_idx = token_idx;
      ladders_count += 1;
    }
  }

  return ladders_count;
}

// @Todo: Is there a good reason we don't set the level's 'map' member in here
function G_Level
g_level_from_tilemap(G_TileMap *map)
{
  G_Level level = {0};

  level.ore_count = g_ore_count_from_tilemap(map);
  level.player = g_player_from_tilemap(map);
  level.ground_enemies_count = g_ground_enemies_from_tilemap(level.ground_enemies, map);
  level.air_enemies_count = g_air_enemies_from_tilemap(level.air_enemies, map);
  level.rsrc_tiles_count = g_rsrc_tiles_from_tilemap(level.rsrc_tiles, map);

  G_LevelBoulderInfo boulders = g_boulders_from_tilemap(level.small_boulders, level.large_boulders, map);
  level.small_boulders_count = boulders.small_count;
  level.large_boulders_count = boulders.large_count;

  level.ladders_count = g_ladders_from_tilemap(level.ladders, map);

  return level;
}

//
// Entities
//

// @Todo: small boulder shouldn't be able to be pushed to ladder, but should be able to be pushed to exit.
function G_EntityMoveResult
g_entity_move(G_Entity *entity, G_Level *level, S32 dx, S32 dy, G_EntityMoveTransition move_transition)
{
  G_EntityMoveResult result = {0};

  B32 entity_moving = entity->move.active;
  if (!entity_moving) {
    G_TileMap *map = level->map;
    V2F32 delta = v2f32((F32)dx, (F32)dy);

    S32 map_width  = map->width;
    S32 map_height = map->height;

    V2F32 ent_pos = entity->pos;
    V2F32 dst_pos = v2f32_add(ent_pos, delta);

    F32 biased_dst_x = dst_pos.x + 0.5f;
    F32 biased_dst_y = dst_pos.y + 0.5f;

    B32 dst_in_map = (biased_dst_x >= 0 && biased_dst_x < map_width &&
                      biased_dst_y >= 0 && biased_dst_y < map_height);
    if (dst_in_map) {
      S32 ent_idx = (S32)(ent_pos.x + ent_pos.y * map_width + 0.5f);
      S32 dst_idx = ent_idx + (dx + dy * map_width);

      G_TileToken dst_tile = map->tokens[dst_idx];
      G_TileToken ent_tile = map->tokens[ent_idx];

      B32 should_move = 0;

      if (dst_tile == G_TileToken_Empty) {
        should_move = 1;
      }

      if (dst_tile & G_TileToken_BoulderSmall) {
        G_Entity *ent = g_small_boulder_from_tilemap_idx(level, dst_idx);
        should_move = g_entity_move(ent, level, dx, dy, move_transition).moved;
      }

      B32 to_ladder = 0;
      B32 from_ladder = 0;
      B32 to_exit = 0;
      B32 from_exit = 0;

      if (ent_tile & G_TileToken_Player) {
        if (ent_tile & G_TileToken_Ladder) {
          from_ladder = 1;
        }
        if (dst_tile & G_TileToken_Ladder) {
          to_ladder = 1;
          should_move = 1;
          // Can't jump up to a ladder from a non-ladder tile below the ladder
          if (!(ent_tile & G_TileToken_Ladder) && dy < 0) {
            to_ladder = 0;
            should_move = 0;
          }
        }
      }
      else if (ent_tile & G_TileToken_BoulderSmall) {
        if (dst_tile & G_TileToken_EnemyGround) {
          G_Entity *ent = g_ground_enemy_from_tilemap_idx(level, dst_idx);
          should_move = g_entity_move(ent, level, dx, dy, move_transition).moved;
        }
        else if (dst_tile & G_TileToken_EnemyAir) {
          G_Entity *ent = g_air_enemy_from_tilemap_idx(level, dst_idx);
          should_move = g_entity_move(ent, level, dx, dy, move_transition).moved;
        }
        else if (dst_tile == G_TileToken_Exit) {
          should_move = 1;
        }
        else if (dst_tile & G_TileToken_Ladder) {
          should_move = 0;
        }
      }

      // Need to update these in case we pushed a tile and put the map
      // in a different state than we read initially
      dst_tile = map->tokens[dst_idx];
      ent_tile = map->tokens[ent_idx];

      if (ent_tile & G_TileToken_Exit) {
        from_exit = 1;
      }
      if (dst_tile & G_TileToken_Exit) {
        to_exit = 1;
        should_move = 1;
      }

      B32 exit_attempted = 0;

      if (should_move) {
        g_transition_v2f32_start(&entity->move,
          ent_pos, dst_pos,
          move_transition.speed, move_transition.curve);

        G_TileToken mover = (ent_tile & G_TileToken_Player) ? G_TileToken_Player : G_TileToken_BoulderSmall;

        if (to_exit) {
          map->tokens[ent_idx] = (G_TileToken)((U32)ent_tile & ~(U32)mover);
          map->tokens[dst_idx] = (G_TileToken)((U32)dst_tile | (U32)mover);
          G_TileToken token_below_exit  = map->tokens[dst_idx + map_width];
          if (token_below_exit & G_TileToken_Ladder) { // Can only approach exit from below on a ladder
            exit_attempted = 1;
          }
        }
        else if (from_exit) {
          map->tokens[ent_idx] = G_TileToken_Exit;
          map->tokens[dst_idx] = (G_TileToken)((U32)dst_tile | (U32)mover);
        }
        else {
          map->tokens[dst_idx] = (G_TileToken)((U32)dst_tile | (U32)mover);
          map->tokens[ent_idx] = (G_TileToken)(((U32)ent_tile & ~(U32)mover) | (U32)G_TileToken_Empty);
        }

        entity->tilemap_idx = dst_idx;
      }

      result.moved = should_move;
      result.dst_token = dst_tile;
      result.dst_idx = dst_idx;
      result.exit_attempted = exit_attempted;
    }
  }

  return result;
}

function G_EntityCrushResult
g_entity_crush(G_Entity *entity, G_Level *level)
{
  G_EntityCrushResult result = {0};

  G_TileMap *map = level->map;
  S32 dx = 0;
  S32 dy = 1;
  V2F32 delta = v2f32((F32)dx, (F32)dy);

  S32 map_width  = map->width;
  S32 map_height = map->height;

  V2F32 ent_pos = entity->pos;
  V2F32 dst_pos = v2f32_add(ent_pos, delta);

  F32 biased_dst_x = dst_pos.x + 0.5f;
  F32 biased_dst_y = dst_pos.y + 0.5f;

  B32 dst_in_map = (biased_dst_x >= 0 && biased_dst_x < map_width &&
                    biased_dst_y >= 0 && biased_dst_y < map_height);
  if (dst_in_map) {
    S32 ent_idx = (S32)(ent_pos.x + ent_pos.y * map_width + 0.5f);
    S32 dst_idx = ent_idx + (dx + dy * map_width);

    G_TileToken src_tile = G_TileToken_Empty;
    G_TileToken dst_tile = map->tokens[dst_idx];
    G_TileToken ent_tile = map->tokens[ent_idx];

    B32 can_crush = 1;
    G_Entity *crushed_entity = 0;

    if (dst_tile & G_TileToken_Player) {
      crushed_entity = &level->player;
      //level->player.health = 0;
    }
    else if (dst_tile & G_TileToken_EnemyGround) {
      G_Entity *ent = g_ground_enemy_from_tilemap_idx(level, dst_idx);
      crushed_entity = ent;
      //ent->health = 0;
    }
    else if (dst_tile & G_TileToken_EnemyAir) {
      G_Entity *ent = g_air_enemy_from_tilemap_idx(level, dst_idx);
      crushed_entity = ent;
      //ent->health = 0;
    }
    else if (dst_tile & G_TileToken_Resource) {
      G_Entity *ent = g_rsrc_tile_from_tilemap_idx(level, dst_idx);
      crushed_entity = ent;
      //ent->health = 0;
    }
    else if (dst_tile & G_TileToken_BoulderSmall) {
      can_crush = 0;
    }
    else if (dst_tile & G_TileToken_BoulderLarge) {
      can_crush = 0;
    }

    if (can_crush) {
      F32 tr_speed = 2.25f;
      G_TransitionCurve tr_curve = G_TransitionCurve_QuinticEaseInOut;
      g_transition_v2f32_start(&entity->move, ent_pos, dst_pos,
                               tr_speed, tr_curve);

      // Crushing is deferred so that gameplay code can check whether
      // the crushing entity is visually overlapped with the crushed item before
      // making any changes.
      if (crushed_entity) {
        level->crush_target.entity = crushed_entity;
        level->crush_target.entity->tilemap_idx = dst_idx;
      }

      map->tokens[ent_idx] = src_tile;
      map->tokens[dst_idx] = ent_tile;
      entity->tilemap_idx = dst_idx;
      result.crushed_token = dst_tile;
    }
  }

  return result;
}

function void
g_entity_sink(G_Entity *entity, G_Level *level)
{
  B32 entity_moving = entity->move.active;
  if (!entity_moving) {
    G_TileMap *map = level->map;

    V2F32 delta = v2f32(0, 1);

    S32 map_width  = map->width;
    S32 map_height = map->height;

    V2F32 ent_pos = entity->pos;
    V2F32 dst_pos = v2f32_add(ent_pos, delta);

    F32 biased_dst_x = dst_pos.x + 0.5f;
    F32 biased_dst_y = dst_pos.y + 0.5f;

    B32 dst_in_map = (biased_dst_x >= 0 && biased_dst_x < map_width &&
                      biased_dst_y >= 0 && biased_dst_y < map_height);
    if (dst_in_map) {
      S32 ent_idx = (S32)(ent_pos.x + ent_pos.y * map_width + 0.5f);

      G_TileToken src_tile = G_TileToken_Empty;
      G_TileToken ent_tile = map->tokens[ent_idx];

      // @Todo: This is garbage
      U32 dst_idx = ent_idx;
      G_TileToken dst_tile = map->tokens[dst_idx];
      S32 drop_count = 0;
      for (;;) {
        dst_idx += map_width;
        dst_tile = map->tokens[dst_idx];
        if (!(dst_tile & G_TileToken_Lava)) {
          break;
        }
        drop_count += 1;
        dst_pos.y += 1;
      }

      // @Todo: Decrement drop count?
      dst_idx -= map_width;
      dst_tile = map->tokens[dst_idx];
      dst_pos.y -= 1;

      F32 tr_speed = 6.25f;
      if (ent_tile == G_TileToken_Player) {
        tr_speed = 1.2f;
      }
      G_TransitionCurve tr_curve = G_TransitionCurve_QuinticEaseInOut;

      if (drop_count > 0) {
        g_transition_v2f32_start(&entity->move, ent_pos, dst_pos,
                                 tr_speed, tr_curve);

        map->tokens[ent_idx] = src_tile;
        map->tokens[dst_idx] = (G_TileToken)((U32)map->tokens[dst_idx] | (U32)ent_tile);
        entity->tilemap_idx = dst_idx;
      }
    }
  }
}

function G_EntityGravityResult
g_entity_apply_gravity(G_Entity *entity, G_Level *level)
{
  G_EntityGravityResult result = {0};

  B32 entity_moving = entity->move.active;
  if (!entity_moving) {
    G_TileMap *map = level->map;

    V2F32 delta = v2f32(0, 1);

    S32 map_width  = map->width;
    S32 map_height = map->height;

    V2F32 ent_pos = entity->pos;
    V2F32 dst_pos = v2f32_add(ent_pos, delta);

    F32 biased_dst_x = dst_pos.x + 0.5f;
    F32 biased_dst_y = dst_pos.y + 0.5f;

    B32 dst_in_map = (biased_dst_x >= 0 && biased_dst_x < map_width &&
                      biased_dst_y >= 0 && biased_dst_y < map_height);

    S32 ent_idx = (S32)(ent_pos.x + ent_pos.y * map_width + 0.5f);
    //G_TileToken ent_tile = map->tokens[ent_idx];
    //B32 ent_on_ladder = ent_tile & G_TileToken_Ladder;

    if (dst_in_map) {
      G_TileToken src_tile = G_TileToken_Empty;
      G_TileToken ent_tile = map->tokens[ent_idx];
      if (ent_tile & G_TileToken_Exit) {
        src_tile = G_TileToken_Exit;
        ent_tile = (G_TileToken)((U32)ent_tile & ~(U32)G_TileToken_Exit);
      }

      U32 dst_idx = ent_idx;
      G_TileToken dst_tile = map->tokens[dst_idx];
      S32 drop_count = 0;
      for (;;) {
        dst_idx += map_width;
        dst_tile = map->tokens[dst_idx];
        if ((dst_tile != G_TileToken_Empty) && (dst_tile != G_TileToken_Exit)) {
          break;
        }
        drop_count += 1;
        dst_pos.y += 1;
      }

      // @Todo: Decrement drop count?
      dst_idx -= map_width;
      dst_tile = map->tokens[dst_idx];
      dst_pos.y -= 1;

      U32 landed_on_idx = dst_idx + map_width; // @Note: Probably need to clamp.
      G_TileToken landed_on_tile = map->tokens[landed_on_idx];

      F32 tr_speed = 4.25f;
      G_TransitionCurve tr_curve = G_TransitionCurve_QuinticEaseInOut;

      if (drop_count > 0) {
        g_transition_v2f32_start(&entity->move, ent_pos, dst_pos,
                                 tr_speed, tr_curve);

        map->tokens[ent_idx] = src_tile;
        map->tokens[dst_idx] = (G_TileToken)((U32)dst_tile | (U32)ent_tile);
        entity->tilemap_idx = dst_idx;
      }

      result.drop_count = drop_count;
      result.ent_idx = ent_idx;
      result.dst_idx = dst_idx;
      result.landed_on_idx = landed_on_idx;
      result.dst_token = dst_tile;
      result.landed_on_token = landed_on_tile;
    }
  }

  return result;
}

function G_EntityMineResult
g_entity_mine(G_Entity *entity, G_Level *level, G_ResourceContext *rsrc, S32 dx, S32 dy)
{
  G_EntityMineResult result = {0};

  B32 entity_moving = entity->move.active;
  B32 entity_can_mine = g_rsrc_get_rsrc_count(rsrc) != 0;

  if (!entity_moving) {
    G_TileMap *map = level->map;
    V2F32 delta = v2f32((F32)dx, (F32)dy);

    S32 map_width  = map->width;
    S32 map_height = map->height;

    V2F32 ent_pos = entity->pos;
    V2F32 dst_pos = v2f32_add(ent_pos, delta);

    F32 biased_dst_x = dst_pos.x + 0.5f;
    F32 biased_dst_y = dst_pos.y + 0.5f;

    B32 dst_in_map = (biased_dst_x >= 0 && biased_dst_x < map_width &&
                      biased_dst_y >= 0 && biased_dst_y < map_height);
    if (dst_in_map) {
      S32 ent_idx = (S32)(ent_pos.x + ent_pos.y * map_width + 0.5f);
      S32 dst_idx = ent_idx + (dx + dy * map_width);

      G_TileToken ent_tile = map->tokens[ent_idx];
      G_TileToken dst_tile = map->tokens[dst_idx];

      B32 mined = 0;

      // @Todo: Redunancy

      if (entity_can_mine) {
        if (dst_tile & G_TileToken_Dirt) {
          map->tokens[dst_idx] = G_TileToken_Empty;
          g_rsrc_change(rsrc, -1, 0);
          mined = 1;
        }
        else if (dst_tile & G_TileToken_StoneT1) {
          map->tokens[dst_idx] = (G_TileToken)((U32)map->tokens[dst_idx] >> 1);
          g_rsrc_change(rsrc, -1, 0);
          mined = 1;
        }
        else if (dst_tile & G_TileToken_StoneT0) {
          map->tokens[dst_idx] = G_TileToken_Empty;
          g_rsrc_change(rsrc, -1, 0);
          mined = 1;
        }
        else if (dst_tile & G_TileToken_OreT2) {
          map->tokens[dst_idx] = (G_TileToken)((U32)map->tokens[dst_idx] >> 1);
          g_rsrc_change(rsrc, -1, 0);
          mined = 1;
        }
        else if (dst_tile & G_TileToken_OreT1) {
          map->tokens[dst_idx] = (G_TileToken)((U32)map->tokens[dst_idx] >> 1);
          g_rsrc_change(rsrc, -1, 0);
          mined = 1;
        }
        else if (dst_tile & G_TileToken_OreT0) {
          map->tokens[dst_idx] = G_TileToken_Empty;
          g_rsrc_change(rsrc, -1, 1);
          mined = 1;
        }
      }

      if (ent_tile & G_TileToken_Player) {
        G_Entity *dst_ent = 0;
        if (entity_can_mine) {
          if (dst_tile & G_TileToken_EnemyGround) {
            dst_ent = g_ground_enemy_from_tilemap_idx(level, dst_idx);
            g_rsrc_change(rsrc, -1, 0);
          }
          else if (dst_tile & G_TileToken_EnemyAir) {
            dst_ent = g_air_enemy_from_tilemap_idx(level, dst_idx);
            g_rsrc_change(rsrc, -1, 0);
          }
          else if (dst_tile & G_TileToken_Resource) {
            dst_ent = g_rsrc_tile_from_tilemap_idx(level, dst_idx);
            g_rsrc_change(rsrc, 2, 0);
          }
        }

        if (dst_ent) {
          dst_ent->health -= 1;
          if (dst_ent->health <= 0) {
            mined = 1;
            map->tokens[dst_idx] = G_TileToken_Empty;
          }
        }
      }

      result.mined = mined;
      result.dst_idx = dst_idx;
      result.dst_token = dst_tile;
    }
  }

  return result;
}

//
// Levels
//

function G_LevelSimResult
g_simulate_level(G_Level *level, G_UndoContext *undo, G_Input *input, G_ResourceContext *rsrc, F32 delta_time)
{
  G_LevelSimResult result = {0};

  S32 dx = 0;
  S32 dy = 0;

  dy +=       (g_key_pressed(input, G_Key_S) || g_key_pressed(input, G_Key_Down));
  dy -=       (g_key_pressed(input, G_Key_W) || g_key_pressed(input, G_Key_Up));
  dx -= !dy * (g_key_pressed(input, G_Key_A) || g_key_pressed(input, G_Key_Left));
  dx += !dy * (g_key_pressed(input, G_Key_D) || g_key_pressed(input, G_Key_Right));

  dx = Clamp(dx, -1, 1);
  dy = Clamp(dy, -1, 1);

  // @Note: Maybe you can create a function that returns the data calculated in the beginning of used by both _mine() and _move(), that can then be passed to both.

  G_TileMap *map = level->map;
  G_Entity *player = &level->player;

  G_EntityGravityResult gravity = g_entity_apply_gravity(player, level);
  if (gravity.landed_on_token & G_TileToken_Lava) {
    g_entity_sink(player, level);
    level->landed_on_lava = 1;
  }
  B32 movement_done = g_transition_v2f32_update(&player->move, &player->pos, delta_time);

  // Death by lava! AAAA!
  if (level->landed_on_lava && movement_done) {
    B32 player_on_last_row = (player->pos.y >= level->map->height-1);
    if (player_on_last_row) {
      player->health = 0;
      result.lost = 1;
      level->landed_on_lava = 0;
    }
  }

  U32 player_tile_idx = player->tilemap_idx;
  U32 below_tile_idx = Clamp(player_tile_idx+map->width, 0, map->width*map->height) ;
  G_TileToken below_tile = map->tokens[below_tile_idx];
  B32 below_tile_is_enemy =
  (below_tile == G_TileToken_EnemyAir) || (below_tile == G_TileToken_EnemyGround);

  if (!player->move.active && below_tile_is_enemy) {
    result.lost = 1;
  }

  // Small boulders
  U32 small_boulders_count = level->small_boulders_count;
  G_Entity *small_boulders = level->small_boulders;
  for (U32 boulder_idx = 0; boulder_idx < small_boulders_count; boulder_idx += 1) {
    G_Entity *boulder = &small_boulders[boulder_idx];

    G_EntityGravityResult gravity = g_entity_apply_gravity(boulder, level);
    if (gravity.landed_on_token & G_TileToken_Lava) {
      g_entity_sink(boulder, level);
    }
    U32 landed_on_idx = gravity.landed_on_idx;
    G_TileToken landed_on_token = gravity.landed_on_token;

    B32 landed_on_air_enemy = landed_on_token & G_TileToken_EnemyAir;
    G_Entity *enemy = g_air_enemy_from_tilemap_idx(level, landed_on_idx);
    if (landed_on_air_enemy && absf32(enemy->pos.y - boulder->pos.y) <= 1.05f) {
      G_Entity *ent = g_air_enemy_from_tilemap_idx(level, landed_on_idx);
      gravity = g_entity_apply_gravity(ent, level);
      if (gravity.landed_on_token & G_TileToken_Lava) {
        g_entity_sink(ent, level);
      }
    }

    g_transition_v2f32_update(&boulder->move, &boulder->pos, delta_time);
  }

  // Large boulders
  U32 large_boulders_count = level->large_boulders_count;
  G_Entity *large_boulders = level->large_boulders;
  for (U32 boulder_idx = 0; boulder_idx < large_boulders_count; boulder_idx += 1) {
    G_Entity *boulder = &large_boulders[boulder_idx];
    G_EntityGravityResult gravity = g_entity_apply_gravity(boulder, level);
    if (gravity.landed_on_token & G_TileToken_Lava) {
      g_entity_sink(boulder, level);
    }
    else {
      if (gravity.drop_count >= 1) {
        level->should_crush = 1;
      }
    }
    // Prevent the player from moving when a boulder is falling/crushing.
    if (boulder->move.active) {
      dx = dy = 0;
    }

#if 0
    // Finish crushing tile if the boulder has partially begun to visually overlap it.
    B32 movement_halfway_done = (boulder->move.t >= 0.5f);
    if (movement_halfway_done) {
      map->tokens[level->crush_target.ent_idx] = level->crush_target.src_tile;
      map->tokens[level->crush_target.dst_idx] = level->crush_target.ent_tile;
      boulder->tilemap_idx = level->crush_target.dst_idx;
      MemoryZeroStruct(&level->crush_target);
    }
#endif

    // Finish crushing entity if the boulder has completely visually overlapped it.
    B32 movement_done = g_transition_v2f32_update(&boulder->move, &boulder->pos, delta_time);
    if (movement_done) {
      if (level->crush_target.entity) {
        level->crush_target.entity->health = 0;
      }
      MemoryZeroStruct(&level->crush_target);
    }

    // Initiate another crush transaction
    if (movement_done && level->should_crush) {
      G_EntityCrushResult crush_result = g_entity_crush(boulder, level);
      G_TileToken crushed = crush_result.crushed_token;
      B32 did_crush_ore =
      (crushed & G_TileToken_OreT2) ||
      (crushed & G_TileToken_OreT1) ||
      (crushed & G_TileToken_OreT0);
      if (did_crush_ore) {
        g_rsrc_change(rsrc, 0, 1);
      }
      level->should_crush = 0;
    }

    B32 boulder_at_player =
    (absf32(boulder->pos.y-player->pos.y) <= 0.05f) && (absf32(boulder->pos.x-player->pos.x <= 0.05f));
    if ((player->health == 0) && boulder_at_player) {
      result.lost = 1;
    }
  }

  // Air enemies
  U32 air_enemies_count = level->air_enemies_count;
  G_Entity *air_enemies = level->air_enemies;
  for (U32 enemy_idx = 0; enemy_idx < air_enemies_count; enemy_idx += 1) {
    G_Entity *enemy = &air_enemies[enemy_idx];
    g_transition_v2f32_update(&enemy->move, &enemy->pos, delta_time);
  }

  // Ground enemies
  U32 ground_enemies_count = level->ground_enemies_count;
  G_Entity *ground_enemies = level->ground_enemies;
  for (U32 enemy_idx = 0; enemy_idx < ground_enemies_count; enemy_idx += 1) {
    G_Entity *enemy = &ground_enemies[enemy_idx];

    if (enemy->health) {
      G_EntityGravityResult gravity = g_entity_apply_gravity(enemy, level);
      if (gravity.landed_on_token & G_TileToken_Lava) {
        g_entity_sink(enemy, level);
      }

      g_transition_v2f32_update(&enemy->move, &enemy->pos, delta_time);

      B32 enemy_on_player = absf32(player->pos.y - enemy->pos.y) <= 1.05;
      if ((gravity.landed_on_token & G_TileToken_Player) && enemy_on_player) {
        if (!(gravity.landed_on_token & G_TileToken_Ladder)) {
          result.lost = 1;
          break;
        }
      }
    }
  }

  // Resource tiles
  U32 rsrc_tiles_count = level->rsrc_tiles_count;
  G_Entity *rsrc_tiles = level->rsrc_tiles;
  for (U32 rsrc_tile_idx = 0; rsrc_tile_idx < rsrc_tiles_count; rsrc_tile_idx += 1) {
    G_Entity *rsrc_tile = &rsrc_tiles[rsrc_tile_idx];
    if (rsrc_tile->health > 0) {
      g_entity_apply_gravity(rsrc_tile, level);
      g_transition_v2f32_update(&rsrc_tile->move, &rsrc_tile->pos, delta_time);
    }
  }

  // Ladders
  U32 ladders_count = level->ladders_count;
  G_Entity *ladders = level->ladders;
  for (U32 ladder_idx = 0; ladder_idx < ladders_count; ladder_idx += 1) {
    G_Entity *ladder = &ladders[ladder_idx];
    g_entity_apply_gravity(ladder, level);
    g_transition_v2f32_update(&ladder->move, &ladder->pos, delta_time);
  }

  //
  // Player
  //

  // Ladder placement
  if (g_key_pressed(input, G_Key_Space) &&
    g_rsrc_get_rsrc_count(rsrc) > 0 &&
    !player->move.active)
  {
    G_TileToken *tile_at_player = &level->map->tokens[player->tilemap_idx];
    if (!(*tile_at_player & G_TileToken_Ladder) && !(*tile_at_player & G_TileToken_Exit)) {
      g_undo_push(undo, level, &rsrc->state);
      *tile_at_player = (G_TileToken)((U32)*tile_at_player | (U32)G_TileToken_Ladder);
      g_rsrc_change(rsrc, -1, 0);
    }
  }
  // Moving/mining/attacking
  if (dx || dy) {
    G_HorizontalDirection direction = player->direction;
    if (dx > 0) {
      direction = G_HorizontalDirection_Right;
    }
    else if (dx < 0){
      direction = G_HorizontalDirection_Left;
    }
    B32 should_move = (direction == player->direction);
    player->direction = direction;

    G_EntityMoveTransition tr = { 6.26f, G_TransitionCurve_ExponentialEaseIn };
    if (should_move && !player->move.active) {
      S32 prev_rsrc_count = g_rsrc_get_rsrc_count(rsrc);
      g_undo_push(undo, level, &rsrc->state);

      G_EntityMoveResult move_result = g_entity_move(player, level, dx, dy, tr);
      if (move_result.exit_attempted) {
        if (rsrc->state.ores_count == rsrc->ores_max) {
          result.finished = 1;
        }
      }

      G_EntityMineResult mine_result = g_entity_mine(player, level, rsrc, dx, dy);
      U32 above_mined_tile_idx = mine_result.dst_idx - map->width;
      if (mine_result.mined) {
        // Move to the mined tile if there is not an entity sitting on the mined tile.
        G_Entity *a = g_ground_enemy_from_tilemap_idx(level, above_mined_tile_idx);
        G_Entity *b = g_small_boulder_from_tilemap_idx(level, above_mined_tile_idx);
        G_Entity *c = g_large_boulder_from_tilemap_idx(level, above_mined_tile_idx);
        G_Entity *d = g_rsrc_tile_from_tilemap_idx(level, above_mined_tile_idx);
        if (!(a || b || c || d)) {
          g_entity_move(player, level, dx, dy, tr);
        }
      }

      // Don't keep an undo state for an action that did nothing. Hitting an enemy
      // without killing it isn't considered mining, but it still costs a resource.
      B32 rsrc_changed = (g_rsrc_get_rsrc_count(rsrc) != prev_rsrc_count);
      if (!move_result.moved && !mine_result.mined && !rsrc_changed) {
        g_undo_discard(undo);
      }
    }
  }
  return result;
}

function G_Entity *
g_air_enemy_from_tilemap_idx(G_Level *level, U32 idx)
{
  G_Entity *result = 0;

  U32 enemies_count = level->air_enemies_count;
  G_Entity *enemies = level->air_enemies;

  for (U32 enemy_idx = 0; enemy_idx < enemies_count; enemy_idx += 1) {
    G_Entity *ent = &enemies[enemy_idx];
    if (ent->tilemap_idx == idx) {
      result = ent;
      break;
    }
  }

  return result;
}

function G_Entity *
g_ground_enemy_from_tilemap_idx(G_Level *level, U32 idx)
{
  G_Entity *result = 0;

  U32 enemies_count = level->ground_enemies_count;
  G_Entity *enemies = level->ground_enemies;

  for (U32 enemy_idx = 0; enemy_idx < enemies_count; enemy_idx += 1) {
    G_Entity *ent = &enemies[enemy_idx];
    if (ent->tilemap_idx == idx) {
      result = ent;
      break;
    }
  }

  return result;
}

function G_Entity *
g_small_boulder_from_tilemap_idx(G_Level *level, U32 idx)
{
  G_Entity *result = 0;

  U32 small_boulders_count = level->small_boulders_count;
  G_Entity *small_boulders = level->small_boulders;

  for (U32 boulder_idx = 0; boulder_idx < small_boulders_count; boulder_idx += 1) {
    G_Entity *ent = &small_boulders[boulder_idx];
    if (ent->tilemap_idx == idx) {
      result = ent;
      break;
    }
  }

  return result;
}

function G_Entity *
g_rsrc_tile_from_tilemap_idx(G_Level *level, U32 idx)
{
  G_Entity *result = 0;

  U32 rsrc_tiles_count = level->rsrc_tiles_count;
  G_Entity *rsrc_tiles = level->rsrc_tiles;

  for (U32 rsrc_tile_idx = 0; rsrc_tile_idx < rsrc_tiles_count; rsrc_tile_idx += 1) {
    G_Entity *ent = &rsrc_tiles[rsrc_tile_idx];
    if (ent->tilemap_idx == idx) {
      result = ent;
      break;
    }
  }

  return result;
}

function G_Entity *
g_large_boulder_from_tilemap_idx(G_Level *level, U32 idx)
{
  G_Entity *result = 0;

  U32 large_boulders_count = level->large_boulders_count;
  G_Entity *large_boulders = level->large_boulders;

  for (U32 boulder_idx = 0; boulder_idx < large_boulders_count; boulder_idx += 1) {
    G_Entity *ent = &large_boulders[boulder_idx];
    if (ent->tilemap_idx == idx) {
      result = ent;
      break;
    }
  }

  return result;
}


function G_Entity *
g_ladder_from_tilemap_idx(G_Level *level, U32 idx)
{
  G_Entity *result = 0;

  U32 ladders_count = level->ladders_count;
  G_Entity *ladders = level->ladders;

  for (U32 ladder_idx = 0; ladder_idx < ladders_count; ladder_idx += 1) {
    G_Entity *ent = &ladders[ladder_idx];
    if (ent->tilemap_idx == idx) {
      result = ent;
      break;
    }
  }

  return result;
}

//
// Rendering
//

function void
g_render_sprite(R_Context *renderer, G_Sprite *sprite, F32 x, F32 y, F32 scale, U32 flags)
{
  if (sprite) {
    R_Quad quad = {0};

    quad.rect = {x, y, x + scale, y + scale};
    quad.uv_rect = sprite->uv_rect;

    // @Todo: Implement FlipY
    if (flags & (U32)G_SpriteRenderFlags_FlipX) {
      F32 tmp = quad.uv_rect.x1;
      quad.uv_rect.x1 = quad.uv_rect.x0;
      quad.uv_rect.x0 = tmp;
    }

    V4F32 col = v4f32(1,1,1,1);
    quad.colors[0] = col;
    quad.colors[1] = col;
    quad.colors[2] = col;
    quad.colors[3] = col;

    r_quad(renderer, &quad, sprite->texture);
  }
}

function void
g_render_lava(R_Context *renderer, G_AssetContext *assets, G_TileMap *map)
{
  U32 map_width = map->width;
  U32 map_height = map->height;
  G_TileToken *tokens = map->tokens;
  U32 token_count = map_width*map_height;

  F32 spr_x;
  F32 spr_y;
  F32 scale = 64; // @Note: Temporary
  G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/lava.png"));

  // All other tiles
  for (U32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    spr_x = scale * (token_idx % map_width);
    spr_y = scale * (token_idx / map_width);

    G_TileToken token = tokens[token_idx];
    if (token & G_TileToken_Lava) {
      g_render_sprite(renderer, sprite, spr_x, spr_y, scale, G_SpriteRenderFlags_None);
    }
  }
}

enum G_TileNeighborFlags {
  G_TileNeighborFlags_None,
  G_TileNeighborFlags_N = (1 << 0),
  G_TileNeighborFlags_E = (1 << 1),
  G_TileNeighborFlags_S = (1 << 2),
  G_TileNeighborFlags_W = (1 << 3),
};

global String8 g_dirt_sprite_paths[16] = {
  S8("sprites/dirt_c.png"),    // None
  S8("sprites/dirt_n.png"),    // N
  S8("sprites/dirt_e.png"),    // E
  S8("sprites/dirt_ne.png"),   // N | E
  S8("sprites/dirt_s.png"),    // S
  S8("sprites/dirt_ns.png"),   // N | S
  S8("sprites/dirt_es.png"),   // E | S
  S8("sprites/dirt_nes.png"),  // N | E | S
  S8("sprites/dirt_w.png"),    // W
  S8("sprites/dirt_nw.png"),   // N | W
  S8("sprites/dirt_ew.png"),   // E | W
  S8("sprites/dirt_new.png"),  // N | E | W
  S8("sprites/dirt_sw.png"),   // S | W
  S8("sprites/dirt_nsw.png"),  // N | S | W
  S8("sprites/dirt_esw.png"),  // E | S | W
  S8("sprites/dirt_nesw.png"), // N | E | S | W
};

global String8 g_stone_t0_sprite_paths[16] = {
  S8("sprites/stone_c.png"),
  S8("sprites/stone_n.png"),
  S8("sprites/stone_e.png"),
  S8("sprites/stone_ne.png"),
  S8("sprites/stone_s.png"),
  S8("sprites/stone_ns.png"),
  S8("sprites/stone_es.png"),
  S8("sprites/stone_nes.png"),
  S8("sprites/stone_w.png"),
  S8("sprites/stone_nw.png"),
  S8("sprites/stone_ew.png"),
  S8("sprites/stone_new.png"),
  S8("sprites/stone_sw.png"),
  S8("sprites/stone_nsw.png"),
  S8("sprites/stone_esw.png"),
  S8("sprites/stone_nesw.png"),
};

global String8 g_stone_t1_sprite_paths[16] = {
  S8("sprites/stone_c.png"),
  S8("sprites/stone_n.png"),
  S8("sprites/stone_e.png"),
  S8("sprites/stone_ne.png"),
  S8("sprites/stone_s.png"),
  S8("sprites/stone_ns.png"),
  S8("sprites/stone_es.png"),
  S8("sprites/stone_nes.png"),
  S8("sprites/stone_w.png"),
  S8("sprites/stone_nw.png"),
  S8("sprites/stone_ew.png"),
  S8("sprites/stone_new.png"),
  S8("sprites/stone_sw.png"),
  S8("sprites/stone_nsw.png"),
  S8("sprites/stone_esw.png"),
  S8("sprites/stone_nesw.png"),
};

static U32
g_get_tile_neighbor_flags(G_TileMap *map, S32 idx, U32 kind_mask)
{
  U32 result = 0;

  S32 columns = (S32)map->width;
  S32 rows = (S32)map->height;
  S32 count = columns * rows;

  B32 at_top = (idx < columns);
  B32 at_left = (idx % columns == 0);
  B32 at_right = (idx % columns == columns - 1);
  B32 at_bottom = (idx + columns >= count);

  U32 w = (U32)(at_left   ? 0 : map->tokens[idx - 1]);
  U32 e = (U32)(at_right  ? 0 : map->tokens[idx + 1]);
  U32 s = (U32)(at_bottom ? 0 : map->tokens[idx + columns]);
  U32 n = (U32)(at_top    ? 0 : map->tokens[idx - columns]);

  if (n & kind_mask) result |= G_TileNeighborFlags_N;
  if (e & kind_mask) result |= G_TileNeighborFlags_E;
  if (s & kind_mask) result |= G_TileNeighborFlags_S;
  if (w & kind_mask) result |= G_TileNeighborFlags_W;

  return result;
}

function void
g_render_tilemap(R_Context *renderer, G_AssetContext *assets, G_TileMap *map, F32 x, F32 y, F32 scale)
{
  S32 map_width = map->width;
  S32 map_height = map->height;
  G_TileToken *tokens = map->tokens;
  S32 token_count = map_width * map_height;

  F32 spr_x;
  F32 spr_y;
  G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/empty.png"));

  // Background tiles
  for (S32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    spr_x = x + scale * (token_idx % map_width);
    spr_y = y + scale * (token_idx / map_width);

    g_render_sprite(renderer, sprite, spr_x, spr_y, scale, G_SpriteRenderFlags_None);
  }

  U32 exposed_kinds =
    (U32)G_TileToken_Empty |
    (U32)G_TileToken_Player |
    (U32)G_TileToken_EnemyGround |
    (U32)G_TileToken_EnemyAir |
    (U32)G_TileToken_BoulderSmall |
    (U32)G_TileToken_BoulderLarge |
    (U32)G_TileToken_Resource |
    (U32)G_TileToken_Ladder |
    (U32)G_TileToken_Exit;

  // All other tiles
  for (S32 token_idx = 0; token_idx < token_count; token_idx += 1) {
    sprite = g_assets_get_sprite(assets, S8("sprites/empty.png"));

    spr_x = x + scale * (token_idx % map_width);
    spr_y = y + scale * (token_idx / map_width);

    G_TileToken token = tokens[token_idx];
    switch (token) {
      case G_TileToken_Dirt: {
        U32 neighbors = g_get_tile_neighbor_flags(map, token_idx, exposed_kinds);
        String8 path = g_dirt_sprite_paths[neighbors];
        sprite = g_assets_get_sprite(assets, path);
      }break;

      case G_TileToken_StoneT0: {
        U32 neighbors = g_get_tile_neighbor_flags(map, token_idx, exposed_kinds);
        String8 path = g_stone_t0_sprite_paths[neighbors];
        sprite = g_assets_get_sprite(assets, path);
      }break;

      case G_TileToken_StoneT1: {
        U32 neighbors = g_get_tile_neighbor_flags(map, token_idx, exposed_kinds);
        String8 path = g_stone_t1_sprite_paths[neighbors];
        sprite = g_assets_get_sprite(assets, path);
      }break;

      case G_TileToken_OreT0: {
        sprite = g_assets_get_sprite(assets, S8("sprites/ore_t0.png"));
      }break;

      case G_TileToken_OreT1: {
        sprite = g_assets_get_sprite(assets, S8("sprites/ore_t1.png"));
      }break;

      case G_TileToken_OreT2: {
        sprite = g_assets_get_sprite(assets, S8("sprites/ore_t2.png"));
      }break;

      case G_TileToken_Bedrock: {
        U32 filter = 0;
        U32 neighbors = 0;

        // Edges
        filter = G_TileToken_All & ~G_TileToken_Bedrock;
        neighbors = g_get_tile_neighbor_flags(map, token_idx, filter);

        if (neighbors & G_TileNeighborFlags_W) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_ve.png"));
        }
        else if (neighbors & G_TileNeighborFlags_E) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_vw.png"));
        }
        else if (neighbors & G_TileNeighborFlags_N) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_hs.png"));
        }
        else if (neighbors & G_TileNeighborFlags_S) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_hn.png"));
        }

        // Corners
        filter = G_TileToken_Bedrock;
        neighbors = g_get_tile_neighbor_flags(map, token_idx, filter);

        if ((neighbors & G_TileNeighborFlags_N) && (neighbors & G_TileNeighborFlags_W)) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_cse.png"));
        }
        else if ((neighbors & G_TileNeighborFlags_N) && (neighbors & G_TileNeighborFlags_E)) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_csw.png"));
        }
        else if ((neighbors & G_TileNeighborFlags_S) && (neighbors & G_TileNeighborFlags_W)) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_cne.png"));
        }
        else if ((neighbors & G_TileNeighborFlags_S) && (neighbors & G_TileNeighborFlags_E)) {
          sprite = g_assets_get_sprite(assets, S8("sprites/border_cnw.png"));
        }
      }break;

    }

    if (token & G_TileToken_Exit) {
      sprite = g_assets_get_sprite(assets, S8("sprites/exit.png"));
    }
    if (token & G_TileToken_Ladder) {
      sprite = g_assets_get_sprite(assets, S8("sprites/ladder.png"));
    }

    g_render_sprite(renderer, sprite, spr_x, spr_y, scale, G_SpriteRenderFlags_None);
  }
}

function void
g_render_level(R_Context *renderer, G_AssetContext *assets, G_Level *level, F32 x, F32 y, F32 scale)
{
  g_render_tilemap(renderer, assets, level->map, x, y, scale);

  {
    G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/player.png"));

    G_Entity *player = &level->player;
    F32 scaled_spr_x = x + (scale * player->pos.x);
    F32 scaled_spr_y = y + (scale * player->pos.y);

    U32 flags = 0;
    if (player->direction == G_HorizontalDirection_Left) {
      flags |= (U32)G_SpriteRenderFlags_FlipX;
    }
    g_render_sprite(renderer, sprite, scaled_spr_x, scaled_spr_y, scale, flags);
  }

  // Air enemies
  {
    G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/enemy_air.png"));

    U32 air_enemies_count = level->air_enemies_count;
    G_Entity *air_enemies = level->air_enemies;
    for (U32 enemy_idx = 0; enemy_idx < air_enemies_count; enemy_idx += 1) {
      G_Entity *enemy = &air_enemies[enemy_idx];

      if (enemy->health > 0) {
        F32 scaled_spr_x = x + (scale * enemy->pos.x);
        F32 scaled_spr_y = y + (scale * enemy->pos.y);

        g_render_sprite(renderer, sprite, scaled_spr_x, scaled_spr_y, scale, G_SpriteRenderFlags_None);
      }
    }
  }

  // Ground enemies
  {
    G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/enemy_ground.png"));

    U32 ground_enemies_count = level->ground_enemies_count;
    G_Entity *ground_enemies = level->ground_enemies;
    for (U32 enemy_idx = 0; enemy_idx < ground_enemies_count; enemy_idx += 1) {
      G_Entity *enemy = &ground_enemies[enemy_idx];
      if (enemy->health > 0) {
        F32 scaled_spr_x = x + (scale * enemy->pos.x);
        F32 scaled_spr_y = y + (scale * enemy->pos.y);
        g_render_sprite(renderer, sprite, scaled_spr_x, scaled_spr_y, scale, G_SpriteRenderFlags_None);
      }
    }
  }

  // Small boulders
  {
    G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/boulder_small.png"));

    U32 small_boulders_count = level->small_boulders_count;
    G_Entity *small_boulders = level->small_boulders;

    for (U32 boulder_idx = 0; boulder_idx < small_boulders_count; boulder_idx += 1) {
      G_Entity *boulder = &small_boulders[boulder_idx];
      F32 scaled_spr_x = x + (scale * boulder->pos.x);
      F32 scaled_spr_y = y + (scale * boulder->pos.y);
      g_render_sprite(renderer, sprite, scaled_spr_x, scaled_spr_y, scale, G_SpriteRenderFlags_None);
    }
  }

  // Large boulders
  {
    G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/boulder_large.png"));

    U32 large_boulders_count = level->large_boulders_count;
    G_Entity *large_boulders = level->large_boulders;

    for (U32 boulder_idx = 0; boulder_idx < large_boulders_count; boulder_idx += 1) {
      G_Entity *boulder = &large_boulders[boulder_idx];
      F32 scaled_spr_x = x + (scale * boulder->pos.x);
      F32 scaled_spr_y = y + (scale * boulder->pos.y);
      g_render_sprite(renderer, sprite, scaled_spr_x, scaled_spr_y, scale, G_SpriteRenderFlags_None);
    }
  }

  // Resource tiles
  {
    G_Sprite *sprite = g_assets_get_sprite(assets, S8("sprites/resource.png"));

    U32 rsrc_tiles_count = level->rsrc_tiles_count;
    G_Entity *rsrc_tiles = level->rsrc_tiles;

    for (U32 rsrc_tile_idx = 0; rsrc_tile_idx < rsrc_tiles_count; rsrc_tile_idx += 1) {
      G_Entity *rsrc_tile = &rsrc_tiles[rsrc_tile_idx];
      if (rsrc_tile->health > 0) {
        F32 scaled_spr_x = x + (scale * rsrc_tile->pos.x);
        F32 scaled_spr_y = y + (scale * rsrc_tile->pos.y);
        g_render_sprite(renderer, sprite, scaled_spr_x, scaled_spr_y, scale, G_SpriteRenderFlags_None);
      }
    }
  }

  // Lava
  g_render_lava(renderer, assets, level->map);
}

//
// Map storage and serialization
//

/*

@Todo: Pack
Maps file format (temp):

last_played_idx: 4bytes
maps_count: 4bytes

map0_flags: 4bytes
map0_width: 4bytes
map0_height: 4bytes
map0_tokens: 4bytes[G_TILEMAP_TOKENS_MAX]

...

*/

function G_MapStorage
g_maps_read(String8 path)
{
  G_MapStorage result = {0};

  TempArena scratch = arena_scratch_begin(0,0);
  {
    String8 str = os_file_read(scratch.arena, path);
    if (str.count > 0) {
      U8 *pos = str.data;

      MemoryCopy(&result.last_played_map_idx, pos, sizeof(result.last_played_map_idx));
      pos += sizeof(result.last_played_map_idx);

      MemoryCopy(&result.count, pos, sizeof(result.count));
      pos += sizeof(result.count);

      U32 maps_count = result.count;
      for (U32 map_idx = 0; map_idx < maps_count; map_idx += 1) {
        G_TileMap *map = &result.maps[map_idx];

        MemoryCopy(&map->width, pos, sizeof(map->width));
        pos += sizeof(map->width);

        MemoryCopy(&map->height, pos, sizeof(map->height));
        pos += sizeof(map->height);

        MemoryCopy(&map->flags, pos, sizeof(map->flags));
        pos += sizeof(map->flags);

        MemoryCopy(&map->level_select_offset, pos, sizeof(map->level_select_offset));
        pos += sizeof(map->level_select_offset);

        U32 tokens_size = map->width*map->height*sizeof(G_TileToken);
        MemoryCopy(map->tokens, pos, tokens_size);
        pos += tokens_size;
      }
    }
  }
  arena_scratch_end(scratch);

  return result;
}

// Returns whether everything was written successfully
function B32
g_maps_write(G_MapStorage *maps, String8 path)
{
  B32 result = 0;

  FILE *f = fopen((char *)path.data, "wb");
  if (f) {
    U32 last_played_map_idx = maps->last_played_map_idx;
    fwrite(&last_played_map_idx, sizeof(last_played_map_idx), 1, f);

    U32 maps_count = maps->count;
    fwrite(&maps_count, sizeof(maps_count), 1, f);

    for (U32 map_idx = 0; map_idx < maps_count; map_idx += 1) {
      G_TileMap *map = &maps->maps[map_idx];

      U32 width = map->width;
      U32 height = map->height;

      fwrite(&width, sizeof(width), 1, f);
      fwrite(&height, sizeof(height), 1, f);
      fwrite(&map->flags, sizeof(map->flags), 1, f);
      fwrite(&map->level_select_offset, sizeof(map->level_select_offset), 1, f);

      U32 tokens_size = width*height*sizeof(G_TileToken);
      fwrite(map->tokens, tokens_size, 1, f);
    }

    result = !ferror(f);
    if (fclose(f) != 0) {
      result = 0;
    }
  }

  return result;
}

function G_TileMap
g_maps_get_copy(G_MapStorage *maps, U32 map_idx)
{
  G_TileMap result = {0};
  if (map_idx >= 0 && map_idx < G_MAPS_MAX) {
    MemoryCopy(&result, &maps->maps[map_idx], sizeof(G_TileMap));
  }
  return result;
}
