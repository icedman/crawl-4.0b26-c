#include "impact.h"
#include "../source/externs.h"

#define CW 5
#define CH 6

#define TW 18
#define TH 18

global_t g;

#define O_WALL (22 * 16)

#define O_BUILDING (20 * 16)
#define O_STAIRS_DOWN (O_BUILDING + 10)
#define O_STAIRS_UP (O_BUILDING + 11)
#define O_DOOR_CLOSE (O_BUILDING + 12)
#define O_DOOR_OPEN (O_BUILDING + 13)

#define O_ITEMS (31 * 16)
#define O_GOLD (O_ITEMS + 13)
#define O_GEMS (O_ITEMS + 15)

#define O_WEAPON (39 * 16)
#define O_DARTS (O_WEAPON + 10)
#define O_BOOTS (40 * 16)
#define O_ARMOUR (O_BOOTS + 5)
#define O_RING (O_BOOTS + 7)
#define O_AMULET (O_BOOTS + 8)

#define O_FOOD (35 * 16)
#define O_DRINKS (36 * 16)
#define O_POTION (O_DRINKS + 4)

#define O_MAGIC (43 * 16)
#define O_WAND (O_MAGIC)
#define O_MAGIC_STAFF (O_MAGIC + 1)
#define O_SCROLL (O_MAGIC + 6)
#define O_BOOK (O_MAGIC + 8)
#define O_IDOL (O_MAGIC + 4)

#define O_WORLD (28 * 16)
#define O_DEEP_WATER (O_WORLD + 6)
#define O_SHALLOW_WATER (O_WORLD + 6)

static Callbacks cb_stack[32];
static int cb_stack_index = 0;

static Callbacks cb;

extern struct crawl_environment env;

static void get_tileset_index(unsigned int object, unsigned short *ch,
                              unsigned short *color);
static int get_monster_index(unsigned int type);

int modify_wall(int x, int y, DisplayBuffer *);

void register_callbacks(Callbacks _cb) {
  _cb.name = "";
  memcpy(&cb, &_cb, sizeof(Callbacks));
}

void push_callback_fn(const char *name, callback_t input, callback_t update,
                      callback_t draw) {
  Callbacks cb;
  cb.name = name;
  cb.on_input = input;
  cb.on_update = update;
  cb.on_draw = draw;
  push_callback(cb);
}

void push_callback(Callbacks _cb) {
  memcpy(&cb_stack[cb_stack_index++], &_cb, sizeof(Callbacks));
}

void pop_callback() { cb_stack_index--; }

void wait_for_key(int k, void *) {
  if (k > 0) {
    pop_callback();
  }
}

void pop_callback_on_key() {
  if (cb_stack_index > 0) {
    Callbacks *cb = &cb_stack[cb_stack_index - 1];
    cb->on_input = wait_for_key;
  }
}

void push_wait_callback() {
  Callbacks cb;
  cb.name = "wait";
  cb.on_input = wait_for_key;
  cb.on_update = NULL;
  cb.on_draw = NULL;
  push_callback(cb);
}

static void update(void) {
  callback_t on_input = NULL;
  callback_t on_update = NULL;
  if (cb_stack_index > 0) {
    on_input = cb_stack[cb_stack_index - 1].on_input;
    on_update = cb_stack[cb_stack_index - 1].on_update;
    // printf("%s\n", cb_stack[cb_stack_index - 1].name);
  }
  if (!on_input) {
    on_input = cb.on_input;
  }
  if (!on_update) {
    on_update = cb.on_update;
  }

  if (on_update) {
    on_update(0, NULL);
  }

  if (on_input) {
    if (input_pressed(A_LEFT)) {
      return on_input(A_LEFT, NULL);
    }
    if (input_pressed(A_RIGHT)) {
      return on_input(A_RIGHT, NULL);
    }
    if (input_pressed(A_UP)) {
      return on_input(A_UP, NULL);
    }
    if (input_pressed(A_DOWN)) {
      return on_input(A_DOWN, NULL);
    }
    if (input_pressed(A_JUMP)) {
      return on_input(A_JUMP, NULL);
    }
    if (input_pressed(A_SHOOT)) {
      return on_input(A_SHOOT, NULL);
    }
  }
}

int safe_get_tileset_index(int x, int y, unsigned short *color) {
  *color = 0;
  if (x < 0 || y < 0)
    return 0;
  if (x >= 19 || y >= 19)
    return 0;
  int c = env.show[x][y];
  unsigned short tile = 0;
  get_tileset_index(c, &tile, color);
  return tile;
}

static void draw(void) {
  render_clear(0);

  if (!g.font)
    return;

  if (!cb.on_draw) {
    font_draw(g.font, vec2(200, 120), "callbacks not set", FONT_ALIGN_CENTER);
    return;
  }
  DisplayBuffer db;

  render_push();
  // render_scale(vec2(2.0, 2.0));

  cb.on_draw(0, &db);

  for (int y = 0; y < db.height; y++) {
    int *p = db.data;
    p += (y * db.width);
    for (int x = 0; x < db.height; x++) {
      int c = *p++;
      if (c == 0)
        continue;
      char tmp[2];
      sprintf(tmp, "%c", c);
      font_draw(g.font, vec2(4 + CW * x, 4 + CH * y), tmp, FONT_ALIGN_CENTER);
			// if (c == '@') {
			// 	printf("%d %d\n", x, y);
			// }
    }
  }

  vec2i_t tile_size = {.x = TW, .y = TH};
  for (int y = 0; y < 19; y++) {
    for (int x = 0; x < 19; x++) {
      // tiles
      unsigned short color = 0;
      int tile = safe_get_tileset_index(x, y, &color);
      if (tile != 0 && color != 0) {
        if (tile == O_WALL) {
          tile = modify_wall(x, y, &db);
        }
        vec2_t pos = {.x = x * (TW - 2), .y = y * (TH - 2)};
        image_draw_tile(g.tileset, tile, tile_size, pos);
      }

			// you
			if (y == 9 && x == 9) {
        vec2_t pos = {.x = x * (TW - 2), .y = y * (TH - 2)};
        image_draw_tile(g.tileset, 0, tile_size, pos);
			}
    }
  }

  render_pop();
}

scene_t scene_game = {.update = update, .draw = draw};
entity_vtab_t entity_vtab_other = {};

#ifdef PLATFORM_PLAYDATE
void on_init();
#endif

void main_init(void) {
#ifdef PLATFORM_PLAYDATE
  on_init();
#endif

  // Gamepad
  input_bind(INPUT_GAMEPAD_DPAD_LEFT, A_LEFT);
  input_bind(INPUT_GAMEPAD_DPAD_RIGHT, A_RIGHT);
  input_bind(INPUT_GAMEPAD_L_STICK_LEFT, A_LEFT);
  input_bind(INPUT_GAMEPAD_L_STICK_RIGHT, A_RIGHT);
  input_bind(INPUT_GAMEPAD_B, A_SHOOT);
  input_bind(INPUT_GAMEPAD_A, A_JUMP);

  // Keyboard
  input_bind(INPUT_KEY_D, A_ENTER);
  input_bind(INPUT_KEY_LEFT, A_LEFT);
  input_bind(INPUT_KEY_RIGHT, A_RIGHT);
  input_bind(INPUT_KEY_UP, A_UP);
  input_bind(INPUT_KEY_DOWN, A_DOWN);
  input_bind(INPUT_KEY_A, A_SHOOT);
  input_bind(INPUT_KEY_S, A_JUMP);

  g.font = font("assets/font_04b03.qoi", "assets/font_04b03.json");
  g.tileset = image("assets/Scroll-o-Sprites.qoi");

  engine_set_scene(&scene_game);
}

void main_cleanup(void) {
  printf("cleanup\n");
  images_free();
}

bool safe_is_wall(int x, int y, DisplayBuffer *db) {
	int ax = x + 9;
	int ay = y;
  int *p = db->data;
  p += (ay * db->width);
	p += ax;
	// if (*p == '@') {
	// 	printf("%c %d %d\n", *p, ax, ay);
	// }
	return *p == '#';
}

int modify_wall(int x, int y, DisplayBuffer *db) {
  // unsigned short color = 0;
  // bool left = safe_get_tileset_index(x - 1, y, &color) == O_WALL;
  // bool right = safe_get_tileset_index(x + 1, y, &color) == O_WALL;
  // bool top = safe_get_tileset_index(x, y - 1, &color) == O_WALL;
  // bool bottom = safe_get_tileset_index(x, y + 1, &color) == O_WALL;
	bool left = safe_is_wall(x - 1, y, db);
	bool right = safe_is_wall(x + 1, y, db);
	bool top = safe_is_wall(x, y - 1, db);
	bool bottom = safe_is_wall(x, y + 1, db);
  if (top && bottom && !left && !right) {
    return O_WALL + 1;
  }
  if (!top && bottom && !left && !right) {
    return O_WALL + 1;
  }
  if (top && !bottom && !left && !right) {
    return O_WALL + 2;
  }
  if (!top && bottom && !left && right) {
    return O_WALL + 3;
  }
  if (!top && bottom && left && !right) {
    return O_WALL + 4;
  }
  if (top && !bottom && !left && right) {
    return O_WALL + 5;
  }
  if (top && !bottom && left && !right) {
    return O_WALL + 6;
  }
  if (top && bottom && !left && right) {
    return O_WALL + 7;
  }
  if (top && bottom && left && !right) {
    return O_WALL + 8;
  }
  if (!top && bottom && left && right) {
    return O_WALL + 9;
  }
  if (top && !bottom && left && right) {
    return O_WALL + 10;
  }
  if (top && bottom && left && right) {
    return O_WALL + 11;
  }
  return O_WALL;
}

static void get_tileset_index(unsigned int object, unsigned short *ch,
                              unsigned short *color) {
  ASSERT(color != NULL);
  ASSERT(ch != NULL);

  *color = 1;

  switch (object) {
  case DNGN_UNSEEN:
    *ch = 0;
    break;

  case DNGN_ROCK_WALL:
  case DNGN_PERMAROCK_WALL:
    *color = env.rock_colour;
    *ch = O_WALL;
    break; // remember earth elementals

  // stone in the realm of Zot is coloured the same as rock
  case DNGN_STONE_WALL:
    *color = env.rock_colour;
    // *color =
    //     (player_in_branch(BRANCH_HALL_OF_ZOT) ? env.rock_colour : LIGHTGREY);
    *ch = O_WALL;
    break;

  case DNGN_CLOSED_DOOR:
    *ch = O_DOOR_CLOSE; // 254;
    break;

  case DNGN_METAL_WALL:
    *ch = O_WALL;
    *color = CYAN;
    break;

  case DNGN_SECRET_DOOR:
    *ch = O_WALL;
    *color = env.rock_colour;
    break;

  case DNGN_GREEN_CRYSTAL_WALL:
    *ch = O_WALL;
    *color = GREEN;
    break;

  case DNGN_ORCISH_IDOL:
    *ch = O_IDOL; // '8';
    *color = DARKGREY;
    break;

  case DNGN_WAX_WALL:
    *ch = O_WALL;
    *color = YELLOW;
    break; // wax wall
           /* Anything added here must also be added to the PLAIN_TERMINAL
              viewwindow2 below */

  case DNGN_SILVER_STATUE:
    *ch = O_IDOL; // '8';
    *color = WHITE;
    // Visible_Statue[STATUE_SILVER] = 1;
    break;

  case DNGN_GRANITE_STATUE:
    *ch = O_IDOL; // '8';
    *color = LIGHTGREY;
    break;

  case DNGN_ORANGE_CRYSTAL_STATUE:
    *ch = O_IDOL; // '8';
    *color = LIGHTRED;
    // Visible_Statue[STATUE_ORANGE_CRYSTAL] = 1;
    break;

  case DNGN_LAVA:
    *ch = 247;
    *color = RED;
    break;

  case DNGN_DEEP_WATER:
    *ch = 247; // this wavy thing also used for water elemental
    *color = BLUE;
    break;

  case DNGN_SHALLOW_WATER:
    *ch = 247; // this wavy thing also used for water elemental
    *color = CYAN;
    break;

  case DNGN_FLOOR:
    *color = env.floor_colour;
    *ch = 249;
    break;

  case DNGN_ENTER_HELL:
    *ch = 239;
    *color = RED;
    // seen_other_thing(object);
    break;

  case DNGN_OPEN_DOOR:
    *ch = O_DOOR_OPEN; // 39;
    break;

  case DNGN_BRANCH_STAIRS:
    *ch = 240;
    *color = BROWN;
    break;

  case DNGN_TRAP_MECHANICAL:
    *color = LIGHTCYAN;
    *ch = 94;
    break;

  case DNGN_TRAP_MAGICAL:
    *color = MAGENTA;
    *ch = 94;
    break;

  case DNGN_TRAP_III:
    *color = LIGHTGREY;
    *ch = 94;
    break;

  case DNGN_UNDISCOVERED_TRAP:
    *ch = 249;
    *color = env.floor_colour;
    break;

  case DNGN_ENTER_SHOP:
    *ch = 239;
    *color = YELLOW;

    // seen_other_thing(object);
    break;
    // if I change anything above here, must also change magic mapping!

  case DNGN_ENTER_LABYRINTH:
    *ch = 239;
    *color = LIGHTGREY;
    // seen_other_thing(object);
    break;

  // not sure why we have "odd" here, but "ladders" are special in
  // that they all lead to the first staircase of the next level
  // (and returning from there will take you somewhere different)
  // ... that's why they're brown... it's a warning -- bwr
  case DNGN_ROCK_STAIRS_DOWN:
    *color = BROWN; // ladder    // odd {dlb}
  case DNGN_STONE_STAIRS_DOWN_I:
  case DNGN_STONE_STAIRS_DOWN_II:
  case DNGN_STONE_STAIRS_DOWN_III:
    *ch = O_STAIRS_DOWN; // '>';
    break;

  case DNGN_ROCK_STAIRS_UP:
    *color = BROWN; // ladder    // odd {dlb}
  case DNGN_STONE_STAIRS_UP_I:
  case DNGN_STONE_STAIRS_UP_II:
  case DNGN_STONE_STAIRS_UP_III:
    *ch = O_STAIRS_UP; // '<';
    break;

  case DNGN_ENTER_DIS:
    *color = CYAN;
    *ch = 239;
    break;

  case DNGN_ENTER_GEHENNA:
    *color = RED;
    *ch = 239;
    break;

  case DNGN_ENTER_COCYTUS:
    *color = LIGHTCYAN;
    *ch = 239;
    break;

  case DNGN_ENTER_TARTARUS:
    *color = DARKGREY;
    *ch = 239;
    break;

  case DNGN_ENTER_ABYSS:
    // *color = random2(16);
    // *ch = 239;
    // seen_other_thing(object);
    break;

  case DNGN_EXIT_ABYSS:
    // *color = random2(16);
    *ch = 239;
    break;

  case DNGN_STONE_ARCH:
    *color = LIGHTGREY;
    *ch = 239;
    break;

  case DNGN_ENTER_PANDEMONIUM:
    *color = LIGHTBLUE;
    *ch = 239;
    // seen_other_thing(object);
    break;

  case DNGN_EXIT_PANDEMONIUM:
    *color = LIGHTBLUE;
    *ch = 239;
    break;

  case DNGN_TRANSIT_PANDEMONIUM:
    *color = LIGHTGREEN;
    *ch = 239;
    break;

  case DNGN_ENTER_ORCISH_MINES:
  case DNGN_ENTER_HIVE:
  case DNGN_ENTER_LAIR:
  case DNGN_ENTER_SLIME_PITS:
  case DNGN_ENTER_VAULTS:
  case DNGN_ENTER_CRYPT:
  case DNGN_ENTER_HALL_OF_BLADES:
  case DNGN_ENTER_TEMPLE:
  case DNGN_ENTER_SNAKE_PIT:
  case DNGN_ENTER_ELVEN_HALLS:
  case DNGN_ENTER_TOMB:
  case DNGN_ENTER_SWAMP:
  case 123:
  case 124:
  case 125:
  case 126:
    *color = YELLOW;
    *ch = '>';
    // seen_staircase(object);
    break;

  case DNGN_ENTER_ZOT:
    *color = MAGENTA;
    *ch = 239;
    // seen_staircase(object);
    break;

  case DNGN_RETURN_FROM_ORCISH_MINES:
  case DNGN_RETURN_FROM_HIVE:
  case DNGN_RETURN_FROM_LAIR:
  case DNGN_RETURN_FROM_SLIME_PITS:
  case DNGN_RETURN_FROM_VAULTS:
  case DNGN_RETURN_FROM_CRYPT:
  case DNGN_RETURN_FROM_HALL_OF_BLADES:
  case DNGN_RETURN_FROM_TEMPLE:
  case DNGN_RETURN_FROM_SNAKE_PIT:
  case DNGN_RETURN_FROM_ELVEN_HALLS:
  case DNGN_RETURN_FROM_TOMB:
  case DNGN_RETURN_FROM_SWAMP:
  case 143:
  case 144:
  case 145:
  case 146:
    *color = YELLOW;
    *ch = '<';
    break;

  case DNGN_RETURN_FROM_ZOT:
    *color = MAGENTA;
    *ch = 239;
    break;

  case DNGN_ALTAR_ZIN:
    *color = WHITE;
    *ch = 220;
    // seen_altar(GOD_ZIN);
    break;

  case DNGN_ALTAR_SHINING_ONE:
    *color = YELLOW;
    *ch = 220;
    // seen_altar(GOD_SHINING_ONE);
    break;

  case DNGN_ALTAR_KIKUBAAQUDGHA:
    *color = DARKGREY;
    *ch = 220;
    // seen_altar(GOD_KIKUBAAQUDGHA);
    break;

  case DNGN_ALTAR_YREDELEMNUL:
    *color = DARKGREY; // ((one_chance_in(3)) ? RED : DARKGREY);
    *ch = 220;
    // seen_altar(GOD_YREDELEMNUL);
    break;

  case DNGN_ALTAR_XOM:
    *color = DARKGREY; // random_colour();
    *ch = 220;
    // seen_altar(GOD_XOM);
    break;

  case DNGN_ALTAR_VEHUMET:
    // *color = LIGHTBLUE;
    // if (one_chance_in(3))
    //   *color = LIGHTMAGENTA;
    // if (one_chance_in(3))
    // *color = LIGHTRED;
    *ch = 220;
    // seen_altar(GOD_VEHUMET);
    break;

  case DNGN_ALTAR_OKAWARU:
    *color = CYAN;
    *ch = 220;
    // seen_altar(GOD_OKAWARU);
    break;

  case DNGN_ALTAR_MAKHLEB:
    *color = RED;
    // if (one_chance_in(3))
    //   *color = LIGHTRED;
    // if (one_chance_in(3))
    //   *color = YELLOW;
    *ch = 220;
    // seen_altar(GOD_MAKHLEB);
    break;

  case DNGN_ALTAR_SIF_MUNA:
    *color = BLUE;
    *ch = 220;
    // seen_altar(GOD_SIF_MUNA);
    break;

  case DNGN_ALTAR_TROG:
    *color = RED;
    *ch = 220;
    // seen_altar(GOD_TROG);
    break;

  case DNGN_ALTAR_NEMELEX_XOBEH:
    *color = LIGHTMAGENTA;
    *ch = 220;
    // seen_altar(GOD_NEMELEX_XOBEH);
    break;

  case DNGN_ALTAR_ELYVILON:
    *color = LIGHTGREY;
    *ch = 220;
    // seen_altar(GOD_ELYVILON);
    break;

  case DNGN_BLUE_FOUNTAIN:
    *color = BLUE;
    *ch = 159;
    break;

  case DNGN_SPARKLING_FOUNTAIN:
    *color = LIGHTBLUE;
    *ch = 159;
    break;

  case DNGN_DRY_FOUNTAIN_I:
  case DNGN_DRY_FOUNTAIN_II:
  case DNGN_PERMADRY_FOUNTAIN:
    *color = LIGHTGREY;
    *ch = 159;
    break;

  case 256:
    *ch = '0';
    break;

  case 257:
    *color = CYAN;
    *ch = '~';
    break; /* Invis creature walking through water */

  case 258:
    *ch = O_WEAPON; // ')';
    break;          // weapon )

  case 259:
    *ch = O_ARMOUR; // '[';
    break;          // armour [

  case 260:
    *ch = O_WAND; // '/';
    break;        // wands, etc.

  case 261:
    *ch = O_FOOD; // '%';
    break;        // food

  case 262:
    *ch = O_BOOK; // '+';
    break;        // books +

  case 263:
    *ch = O_SCROLL; // '?';
    break;          // scroll ?

  case 264:
    *ch = O_RING; // '=';
    break;        // ring = etc

  case 265:
    *ch = O_POTION; // '!';
    break;          // potions !

  case 266:
    *ch = O_DARTS; //'(';
    break;         // stones

  case 267:
    *ch = O_BOOK; // '+';
    break;        // book +

  case 268:
    *ch = '%';
    break; // corpses part 1

  case 269:
    *ch = O_MAGIC_STAFF; // '\\';
    break;               // magical staves

  case 270:
    *ch = O_GEMS; // '}';
    break;        // gems

  case 271:
    *ch = '%';
    break; // don't know ?

  case 272:
    *ch = O_GOLD; // '$';
    break;        // $ gold

  case 273:
    *ch = O_AMULET; // '"';
    break;          // amulet

  default: {
    *ch = ((object >= 297) ? get_monster_index(object - 297) : object);
    break;
  }
  }
} // end get_ibm_symbol()

static int get_monster_index(unsigned int mons_type) {
  switch (mons_type) {
  case MONS_GIANT_ANT:
    break;
  case MONS_GIANT_BAT:
    break;
  case MONS_CENTAUR:
    break;
  case MONS_RED_DEVIL:
    break;
  case MONS_ETTIN:
    break;
  case MONS_FUNGUS:
    break;
  case MONS_GOBLIN:
    break;
  case MONS_HOUND:
    break;
  case MONS_IMP:
    break;
  case MONS_JACKAL:
    break;
  case MONS_KILLER_BEE:
    break;
  case MONS_KILLER_BEE_LARVA:
    break;
  case MONS_MANTICORE:
    break;
  case MONS_NECROPHAGE:
    break;
  case MONS_ORC:
    break;
  case MONS_PHANTOM:
    break;
  case MONS_QUASIT:
    break;
  case MONS_RAT:
    break;
  case MONS_SCORPION:
    break;
  case MONS_UGLY_THING:
    break;
  case MONS_FIRE_VORTEX:
    break;
  case MONS_WORM:
    break;
  case MONS_ABOMINATION_SMALL:
    break;
  case MONS_YELLOW_WASP:
    break;
  case MONS_ZOMBIE_SMALL:
    break;
  case MONS_ANGEL:
    break;
  case MONS_GIANT_BEETLE:
    break;
  case MONS_CYCLOPS:
    break;
  case MONS_DRAGON:
    break;
  case MONS_TWO_HEADED_OGRE:
    break;
  case MONS_FIEND:
    break;
  case MONS_GIANT_SPORE:
    break;
  case MONS_HOBGOBLIN:
    break;
  case MONS_ICE_BEAST:
    break;
  case MONS_JELLY:
    break;
  case MONS_KOBOLD:
    break;
  case MONS_LICH:
    break;
  case MONS_MUMMY:
    break;
  case MONS_GUARDIAN_NAGA:
    break;
  case MONS_OGRE:
    break;
  case MONS_PLANT:
    break;
  case MONS_QUEEN_BEE:
    break;
  case MONS_RAKSHASA:
    break;
  case MONS_SNAKE:
    break;
  case MONS_TROLL:
    break;
  case MONS_UNSEEN_HORROR:
    break;
  case MONS_VAMPIRE:
    break;
  case MONS_WRAITH:
    break;
  case MONS_ABOMINATION_LARGE:
    break;
  case MONS_YAK:
    break;
  case MONS_ZOMBIE_LARGE:
    break;
  case MONS_ORC_WARRIOR:
    break;
  case MONS_KOBOLD_DEMONOLOGIST:
    break;
  case MONS_ORC_WIZARD:
    break;
  case MONS_ORC_KNIGHT:
    break;
  case MONS_WYVERN:
    break;
  case MONS_BIG_KOBOLD:
    break;
  case MONS_GIANT_EYEBALL:
    break;
  case MONS_WIGHT:
    break;
  case MONS_OKLOB_PLANT:
    break;
  case MONS_WOLF_SPIDER:
    break;
  case MONS_SHADOW:
    break;
  case MONS_HUNGRY_GHOST:
    break;
  case MONS_EYE_OF_DRAINING:
    break;
  case MONS_BUTTERFLY:
    break;
  case MONS_WANDERING_MUSHROOM:
    break;
  case MONS_EFREET:
    break;
  case MONS_BRAIN_WORM:
    break;
  case MONS_GIANT_ORANGE_BRAIN:
    break;
  case MONS_BOULDER_BEETLE:
    break;
  case MONS_FLYING_SKULL:
    break;
  case MONS_HELL_HOUND:
    break;
  case MONS_MINOTAUR:
    break;
  case MONS_ICE_DRAGON:
    break;
  case MONS_SLIME_CREATURE:
    break;
  case MONS_FREEZING_WRAITH:
    break;
  case MONS_RAKSHASA_FAKE:
    break;
  case MONS_GREAT_ORB_OF_EYES:
    break;
  case MONS_HELLION:
    break;
  case MONS_ROTTING_DEVIL:
    break;
  case MONS_TORMENTOR:
    break;
  case MONS_REAPER:
    break;
  case MONS_SOUL_EATER:
    break;
  case MONS_HAIRY_DEVIL:
    break;
  case MONS_ICE_DEVIL:
    break;
  case MONS_BLUE_DEVIL:
    break;
  case MONS_BEAST:
    break;
  case MONS_IRON_DEVIL:
    break;
  case MONS_GLOWING_SHAPESHIFTER:
    break;
  case MONS_SHAPESHIFTER:
    break;
  case MONS_GIANT_MITE:
    break;
  case MONS_STEAM_DRAGON:
    break;
  case MONS_VERY_UGLY_THING:
    break;
  case MONS_ORC_SORCERER:
    break;
  case MONS_HIPPOGRIFF:
    break;
  case MONS_GRIFFON:
    break;
  case MONS_HYDRA:
    break;
  case MONS_SKELETON_SMALL:
    break;
  case MONS_SKELETON_LARGE:
    break;
  case MONS_HELL_KNIGHT:
    break;
  case MONS_NECROMANCER:
    break;
  case MONS_WIZARD:
    break;
  case MONS_ORC_PRIEST:
    break;
  case MONS_ORC_HIGH_PRIEST:
    break;
  case MONS_HUMAN:
    break;
  case MONS_GNOLL:
    break;
  case MONS_CLAY_GOLEM:
    break;
  case MONS_WOOD_GOLEM:
    break;
  case MONS_STONE_GOLEM:
    break;
  case MONS_IRON_GOLEM:
    break;
  case MONS_CRYSTAL_GOLEM:
    break;
  case MONS_TOENAIL_GOLEM:
    break;
  case MONS_MOTTLED_DRAGON:
    break;
  case MONS_EARTH_ELEMENTAL:
    break;
  case MONS_FIRE_ELEMENTAL:
    break;
  case MONS_AIR_ELEMENTAL:
    break;
  case MONS_ICE_FIEND:
    break;
  case MONS_SHADOW_FIEND:
    break;
  case MONS_BROWN_SNAKE:
    break;
  case MONS_GIANT_LIZARD:
    break;
  case MONS_SPECTRAL_WARRIOR:
    break;
  case MONS_PULSATING_LUMP:
    break;
  case MONS_STORM_DRAGON:
    break;
  case MONS_YAKTAUR:
    break;
  case MONS_DEATH_YAK:
    break;
  case MONS_ROCK_TROLL:
    break;
  case MONS_STONE_GIANT:
    break;
  case MONS_FLAYED_GHOST:
    break;
  case MONS_BUMBLEBEE:
    break;
  case MONS_REDBACK:
    break;
  case MONS_INSUBSTANTIAL_WISP:
    break;
  case MONS_VAPOUR:
    break;
  case MONS_OGRE_MAGE:
    break;
  case MONS_SPINY_WORM:
    break;
  case MONS_DANCING_WEAPON:
    break;
  case MONS_TITAN:
    break;
  case MONS_GOLDEN_DRAGON:
    break;
  case MONS_ELF:
    break;
  case MONS_LINDWURM:
    break;
  case MONS_ELEPHANT_SLUG:
    break;
  case MONS_WAR_DOG:
    break;
  case MONS_GREY_RAT:
    break;
  case MONS_GREEN_RAT:
    break;
  case MONS_ORANGE_RAT:
    break;
  case MONS_BLACK_SNAKE:
    break;
  case MONS_SHEEP:
    break;
  case MONS_GHOUL:
    break;
  case MONS_HOG:
    break;
  case MONS_GIANT_MOSQUITO:
    break;
  case MONS_GIANT_CENTIPEDE:
    break;
  case MONS_IRON_TROLL:
    break;
  case MONS_NAGA:
    break;
  case MONS_FIRE_GIANT:
    break;
  case MONS_FROST_GIANT:
    break;
  case MONS_FIREDRAKE:
    break;
  case MONS_SHADOW_DRAGON:
    break;
  case MONS_YELLOW_SNAKE:
    break;
  case MONS_GREY_SNAKE:
    break;
  case MONS_DEEP_TROLL:
    break;
  case MONS_GIANT_BLOWFLY:
    break;
  case MONS_RED_WASP:
    break;
  case MONS_SWAMP_DRAGON:
    break;
  case MONS_SWAMP_DRAKE:
    break;
  case MONS_SOLDIER_ANT:
    break;
  case MONS_HILL_GIANT:
    break;
  case MONS_QUEEN_ANT:
    break;
  case MONS_ANT_LARVA:
    break;
  case MONS_GIANT_FROG:
    break;
  case MONS_GIANT_BROWN_FROG:
    break;
  case MONS_SPINY_FROG:
    break;
  case MONS_BLINK_FROG:
    break;
  case MONS_GIANT_COCKROACH:
    break;
  case MONS_SMALL_SNAKE:
    break;
  case MONS_SHUGGOTH:
    break;
  case MONS_WOLF:
    break;
  case MONS_WARG:
    break;
  case MONS_BEAR:
    break;
  case MONS_GRIZZLY_BEAR:
    break;
  case MONS_POLAR_BEAR:
    break;
  case MONS_BLACK_BEAR:
    break;
  case MONS_SIMULACRUM_SMALL:
    break;
  case MONS_SIMULACRUM_LARGE:
    break;
  case MONS_WHITE_IMP:
    break;
  case MONS_LEMURE:
    break;
  case MONS_UFETUBUS:
    break;
  case MONS_MANES:
    break;
  case MONS_MIDGE:
    break;
  case MONS_NEQOXEC:
    break;
  case MONS_ORANGE_DEMON:
    break;
  case MONS_HELLWING:
    break;
  case MONS_SMOKE_DEMON:
    break;
  case MONS_YNOXINUL:
    break;
  case MONS_EXECUTIONER:
    break;
  case MONS_GREEN_DEATH:
    break;
  case MONS_BLUE_DEATH:
    break;
  case MONS_BALRUG:
    break;
  case MONS_CACODEMON:
    break;
  case MONS_DEMONIC_CRAWLER:
    break;
  case MONS_SUN_DEMON:
    break;
  case MONS_SHADOW_IMP:
    break;
  case MONS_SHADOW_DEMON:
    break;
  case MONS_LOROCYPROCA:
    break;
  case MONS_SHADOW_WRAITH:
    break;
  case MONS_GIANT_AMOEBA:
    break;
  case MONS_GIANT_SLUG:
    break;
  case MONS_GIANT_SNAIL:
    break;
  case MONS_SPATIAL_VORTEX:
    break;
  case MONS_PIT_FIEND:
    break;
  case MONS_BORING_BEETLE:
    break;
  case MONS_GARGOYLE:
    break;
  case MONS_METAL_GARGOYLE:
    break;
  case MONS_MOLTEN_GARGOYLE:
    break;
  case MONS_PROGRAM_BUG:
    break;
  case MONS_MNOLEG:
    break;
  case MONS_LOM_LOBON:
    break;
  case MONS_CEREBOV:
    break;
  case MONS_GLOORX_VLOQ:
    break;
  case MONS_MOLLUSC_LORD:
    break;
  case MONS_NAGA_MAGE:
    break;
  case MONS_NAGA_WARRIOR:
    break;
  case MONS_ORC_WARLORD:
    break;
  case MONS_DEEP_ELF_SOLDIER:
    break;
  case MONS_DEEP_ELF_FIGHTER:
    break;
  case MONS_DEEP_ELF_KNIGHT:
    break;
  case MONS_DEEP_ELF_MAGE:
    break;
  case MONS_DEEP_ELF_SUMMONER:
    break;
  case MONS_DEEP_ELF_CONJURER:
    break;
  case MONS_DEEP_ELF_PRIEST:
    break;
  case MONS_DEEP_ELF_HIGH_PRIEST:
    break;
  case MONS_DEEP_ELF_DEMONOLOGIST:
    break;
  case MONS_DEEP_ELF_ANNIHILATOR:
    break;
  case MONS_DEEP_ELF_SORCERER:
    break;
  case MONS_DEEP_ELF_DEATH_MAGE:
    break;
  case MONS_BROWN_OOZE:
    break;
  case MONS_AZURE_JELLY:
    break;
  case MONS_DEATH_OOZE:
    break;
  case MONS_ACID_BLOB:
    break;
  case MONS_ROYAL_JELLY:
    break;
  case MONS_TERENCE:
    break;
  case MONS_JESSICA:
    break;
  case MONS_IJYB:
    break;
  case MONS_SIGMUND:
    break;
  case MONS_BLORK_THE_ORC:
    break;
  case MONS_EDMUND:
    break;
  case MONS_PSYCHE:
    break;
  case MONS_EROLCHA:
    break;
  case MONS_DONALD:
    break;
  case MONS_URUG:
    break;
  case MONS_MICHAEL:
    break;
  case MONS_JOSEPH:
    break;
  case MONS_SNORG:
    break;
  case MONS_ERICA:
    break;
  case MONS_JOSEPHINE:
    break;
  case MONS_HAROLD:
    break;
  case MONS_NORBERT:
    break;
  case MONS_JOZEF:
    break;
  case MONS_AGNES:
    break;
  case MONS_MAUD:
    break;
  case MONS_LOUISE:
    break;
  case MONS_FRANCIS:
    break;
  case MONS_FRANCES:
    break;
  case MONS_RUPERT:
    break;
  case MONS_WAYNE:
    break;
  case MONS_DUANE:
    break;
  case MONS_XTAHUA:
    break;
  case MONS_NORRIS:
    break;
  case MONS_ADOLF:
    break;
  case MONS_MARGERY:
    break;
  case MONS_BORIS:
    break;
  case MONS_GERYON:
    break;
  case MONS_DISPATER:
    break;
  case MONS_ASMODEUS:
    break;
  case MONS_ANTAEUS:
    break;
  case MONS_ERESHKIGAL:
    break;
  case MONS_ANCIENT_LICH:
    break;
  case MONS_OOZE:
    break;
  case MONS_VAULT_GUARD:
    break;
  case MONS_CURSE_SKULL:
    break;
  case MONS_VAMPIRE_KNIGHT:
    break;
  case MONS_VAMPIRE_MAGE:
    break;
  case MONS_SHINING_EYE:
    break;
  case MONS_ORB_GUARDIAN:
    break;
  case MONS_DAEVA:
    break;
  case MONS_SPECTRAL_THING:
    break;
  case MONS_GREATER_NAGA:
    break;
  case MONS_SKELETAL_DRAGON:
    break;
  case MONS_TENTACLED_MONSTROSITY:
    break;
  case MONS_SPHINX:
    break;
  case MONS_ROTTING_HULK:
    break;
  case MONS_GUARDIAN_MUMMY:
    break;
  case MONS_GREATER_MUMMY:
    break;
  case MONS_MUMMY_PRIEST:
    break;
  case MONS_CENTAUR_WARRIOR:
    break;
  case MONS_YAKTAUR_CAPTAIN:
    break;
  case MONS_KILLER_KLOWN:
    break;
  case MONS_ELECTRIC_GOLEM:
    break;
  case MONS_BALL_LIGHTNING:
    break;
  case MONS_ORB_OF_FIRE:
    break;
  case MONS_QUOKKA:
    break;
  case MONS_EYE_OF_DEVASTATION:
    break;
  case MONS_MOTH_OF_WRATH:
    break;
  case MONS_DEATH_COB:
    break;
  case MONS_CURSE_TOE:
    break;
  case MONS_GOLD_MIMIC:
    break;
  case MONS_WEAPON_MIMIC:
    break;
  case MONS_ARMOUR_MIMIC:
    break;
  case MONS_SCROLL_MIMIC:
    break;
  case MONS_POTION_MIMIC:
    break;
  case MONS_HELL_HOG:
    break;
  case MONS_SERPENT_OF_HELL:
    break;
  case MONS_BOGGART:
    break;
  case MONS_QUICKSILVER_DRAGON:
    break;
  case MONS_IRON_DRAGON:
    break;
  case MONS_SKELETAL_WARRIOR:
    break;
  case MONS_PLAYER_GHOST:
    break;
  case MONS_PANDEMONIUM_DEMON:
    break;
  case MONS_GIANT_NEWT:
    break;
  case MONS_GIANT_GECKO:
    break;
  case MONS_GIANT_IGUANA:
    break;
  case MONS_GILA_MONSTER:
    break;
  case MONS_KOMODO_DRAGON:
    break;
  case MONS_LAVA_WORM:
    break;
  case MONS_LAVA_FISH:
    break;
  case MONS_LAVA_SNAKE:
    break;
  case MONS_SALAMANDER:
    break;
  case MONS_BIG_FISH:
    break;
  case MONS_GIANT_GOLDFISH:
    break;
  case MONS_ELECTRICAL_EEL:
    break;
  case MONS_JELLYFISH:
    break;
  case MONS_WATER_ELEMENTAL:
    break;
  case MONS_SWAMP_WORM:
    break;
  default:
    break;
  }
  return 8 * 16;
}
