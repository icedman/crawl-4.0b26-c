/*
 *  File:       chardump.cc
 *  Summary:    Dumps character info out to the morgue file.
 *  Written by: Linley Henzell
 *
 *  Change History (most recent first):
 *
 *
 * <4> 19 June 2000    GDL Changed handles to FILE *
 * <3> 6/13/99         BWR Improved spell listing
 * <2> 5/30/99         JDJ dump_spells dumps failure rates (from Brent).
 * <1> 4/20/99         JDJ Reformatted, uses string objects, split out 7
 *                         functions from dump_char, dumps artifact info.
 */

#include "chardump.h"
#include "AppHdr.h"

#ifdef PLATFORM_PLAYDATE
#include "platform.h"
#endif

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if !(defined(__IBMCPP__) || defined(__BCPLUSPLUS__))
#include <unistd.h>
#endif
#include <ctype.h>

#ifdef USE_EMX
#include <sys/types.h>
#endif

#ifdef OS9
#include <stat.h>
#else
#include <sys/stat.h>
#endif

#ifdef DOS
#include <conio.h>
#endif

#include "externs.h"

#include "debug.h"
#include "describe.h"
#include "itemname.h"
#include "items.h"
#include "macro.h"
#include "mutation.h"
#include "player.h"
#include "religion.h"
#include "shopping.h"
#include "skills2.h"
#include "spl-book.h"
#include "spl-cast.h"
#include "spl-util.h"
#include "stuff.h"
#include "version.h"

extern char describe_text[MAX_DESCRIBE_TEXT_LEN];
extern int describe_len;

// ========================================================================
//      Internal Functions
// ========================================================================

// fillstring() is a hack to get around a missing constructor in
// Borland C++ implementation of the STD basic_string.   Argh!!!
#if 0
static std::string fillstring(size_t strlen, char filler) {
  std::string s;

  for (size_t i = 0; i < strlen; i++)
    s += filler;

  return s;
}
#endif

//---------------------------------------------------------------
//
// munge_description
//
// Convert dollar signs to EOL and word wrap to 80 characters.
// (for some obscure reason get_item_description uses dollar
// signs instead of EOL).
//  - It uses $ signs because they're easier to manipulate than the EOL
//  macro, which is of uncertain length (well, that and I didn't know how
//  to do it any better at the time) (LH)
//---------------------------------------------------------------
#if 0
static std::string munge_description(const std::string &inStr) {
  std::string outStr;

  outStr.reserve(inStr.length() + 32);

  const long kIndent = 3;
  long lineLen = kIndent;

  long i = 0;

  outStr += fillstring(kIndent, ' ');

  while (i < (long)inStr.length()) {
    char ch = inStr[i];

    if (ch == '$') {
      outStr += EOL;

      outStr += fillstring(kIndent, ' ');
      lineLen = kIndent;

      while (inStr[++i] == '$')
        ;
    } else if (isspace(ch)) {
      if (lineLen >= 79) {
        outStr += EOL;
        outStr += fillstring(kIndent, ' ');
        lineLen = kIndent;

      } else if (lineLen > 0) {
        outStr += ch;
        ++lineLen;
      }
      ++i;
    } else {
      std::string word;

      while (i < (long)inStr.length() && lineLen + (long)word.length() < 79 &&
             !isspace(inStr[i]) && inStr[i] != '$') {
        word += inStr[i++];
      }

      if (lineLen + word.length() >= 79) {
        outStr += EOL;
        outStr += fillstring(kIndent, ' ');
        lineLen = kIndent;
      }

      outStr += word;
      lineLen += word.length();
    }
  }

  outStr += EOL;

  return (outStr);
} // end munge_description()
#endif

//---------------------------------------------------------------
//
// dump_stats
//
//---------------------------------------------------------------
static void dump_stats() {
  char st_prn[20];

  APPEND_DESCRIPTION(you.your_name);
  APPEND_DESCRIPTION(" the ");

  APPEND_DESCRIPTION(player_title());
  APPEND_DESCRIPTION(" (");
  APPEND_DESCRIPTION(
      species_name(you.species, you.experience_level, false, false, true));
  APPEND_DESCRIPTION(")");
  APPEND_DESCRIPTION(EOL);

  APPEND_DESCRIPTION("(Level ");
  Itoa(you.experience_level, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  APPEND_DESCRIPTION(" ");
  APPEND_DESCRIPTION(you.class_name);
  APPEND_DESCRIPTION(")");
  APPEND_DESCRIPTION(EOL EOL);

  if (you.real_time != -1) {
    const time_t curr = you.real_time + (time(NULL) - you.start_time);
    char buff[200];

    make_time_string(curr, buff, sizeof(buff));

    APPEND_DESCRIPTION("Play time: ");
    APPEND_DESCRIPTION(buff);

    APPEND_DESCRIPTION("       Number of turns: ");
    Itoa(you.num_turns, st_prn, 10);
    APPEND_DESCRIPTION(st_prn);
    APPEND_DESCRIPTION(EOL EOL);
  }

  APPEND_DESCRIPTION("Experience : ");
  Itoa(you.experience_level, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  APPEND_DESCRIPTION("/");
  Itoa(you.experience, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  APPEND_DESCRIPTION(EOL);

  APPEND_DESCRIPTION("Strength ");
  Itoa(you.strength, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  if (you.strength < you.max_strength) {
    APPEND_DESCRIPTION("/");
    Itoa(you.max_strength, st_prn, 10);
    APPEND_DESCRIPTION(st_prn);
  }

  APPEND_DESCRIPTION("     Dexterity ");
  Itoa(you.dex, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  if (you.dex < you.max_dex) {
    APPEND_DESCRIPTION("/");
    Itoa(you.max_dex, st_prn, 10);
    APPEND_DESCRIPTION(st_prn);
  }

  APPEND_DESCRIPTION("     Intelligence ");
  Itoa(you.intel, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  if (you.intel < you.max_intel) {
    APPEND_DESCRIPTION("/");
    Itoa(you.max_intel, st_prn, 10);
    APPEND_DESCRIPTION(st_prn);
  }
  APPEND_DESCRIPTION(EOL);

  APPEND_DESCRIPTION("Hit Points : ");
  Itoa(you.hp, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);

  int max_max_hp = you.hp_max + player_rotted();

  if (you.hp < you.hp_max || max_max_hp != you.hp_max) {
    APPEND_DESCRIPTION("/");
    Itoa(you.hp_max, st_prn, 10);
    APPEND_DESCRIPTION(st_prn);

    if (max_max_hp != you.hp_max) {
      APPEND_DESCRIPTION(" (");
      Itoa(max_max_hp, st_prn, 10);
      APPEND_DESCRIPTION(st_prn);
      APPEND_DESCRIPTION(")");
    }

    if (you.hp < 1) {
      APPEND_DESCRIPTION(" ");
      APPEND_DESCRIPTION(((!you.deaths_door) ? "(dead)" : "(almost dead)"));
    }
  }

  APPEND_DESCRIPTION("          Magic Points : ");
  Itoa(you.magic_points, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  if (you.magic_points < you.max_magic_points) {
    APPEND_DESCRIPTION("/");
    Itoa(you.max_magic_points, st_prn, 10);
    APPEND_DESCRIPTION(st_prn);
  }
  APPEND_DESCRIPTION(EOL);

  APPEND_DESCRIPTION("AC : ");
  Itoa(player_AC(), st_prn, 10);
  APPEND_DESCRIPTION(st_prn);

  APPEND_DESCRIPTION("          Evasion : ");
  Itoa(player_evasion(), st_prn, 10);
  APPEND_DESCRIPTION(st_prn);

  APPEND_DESCRIPTION("          Shield : ");
  Itoa(player_shield_class(), st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  APPEND_DESCRIPTION(EOL);

  APPEND_DESCRIPTION("GP : ");
  Itoa(you.gold, st_prn, 10);
  APPEND_DESCRIPTION(st_prn);
  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION(EOL);
} // end dump_stats()

//---------------------------------------------------------------
//
// dump_location
//
//---------------------------------------------------------------
static void dump_location() {
  if (you.level_type != LEVEL_DUNGEON || you.your_level != -1)
    APPEND_DESCRIPTION("You are ");

  if (you.level_type == LEVEL_PANDEMONIUM)
    APPEND_DESCRIPTION("in Pandemonium");
  else if (you.level_type == LEVEL_ABYSS)
    APPEND_DESCRIPTION("in the Abyss");
  else if (you.level_type == LEVEL_LABYRINTH)
    APPEND_DESCRIPTION("in a labyrinth");
  else if (you.where_are_you == BRANCH_DIS)
    APPEND_DESCRIPTION("in Dis");
  else if (you.where_are_you == BRANCH_GEHENNA)
    APPEND_DESCRIPTION("in Gehenna");
  else if (you.where_are_you == BRANCH_VESTIBULE_OF_HELL)
    APPEND_DESCRIPTION("in the Vestibule of Hell");
  else if (you.where_are_you == BRANCH_COCYTUS)
    APPEND_DESCRIPTION("in Cocytus");
  else if (you.where_are_you == BRANCH_TARTARUS)
    APPEND_DESCRIPTION("in Tartarus");
  else if (you.where_are_you == BRANCH_INFERNO)
    APPEND_DESCRIPTION("in the Inferno");
  else if (you.where_are_you == BRANCH_THE_PIT)
    APPEND_DESCRIPTION("in the Pit");
  else if (you.where_are_you == BRANCH_ORCISH_MINES)
    APPEND_DESCRIPTION("in the Mines");
  else if (you.where_are_you == BRANCH_HIVE)
    APPEND_DESCRIPTION("in the Hive");
  else if (you.where_are_you == BRANCH_LAIR)
    APPEND_DESCRIPTION("in the Lair");
  else if (you.where_are_you == BRANCH_SLIME_PITS)
    APPEND_DESCRIPTION("in the Slime Pits");
  else if (you.where_are_you == BRANCH_VAULTS)
    APPEND_DESCRIPTION("in the Vaults");
  else if (you.where_are_you == BRANCH_CRYPT)
    APPEND_DESCRIPTION("in the Crypt");
  else if (you.where_are_you == BRANCH_HALL_OF_BLADES)
    APPEND_DESCRIPTION("in the Hall of Blades");
  else if (you.where_are_you == BRANCH_HALL_OF_ZOT)
    APPEND_DESCRIPTION("in the Hall of Zot");
  else if (you.where_are_you == BRANCH_ECUMENICAL_TEMPLE)
    APPEND_DESCRIPTION("in the Ecumenical Temple");
  else if (you.where_are_you == BRANCH_SNAKE_PIT)
    APPEND_DESCRIPTION("in the Snake Pit");
  else if (you.where_are_you == BRANCH_ELVEN_HALLS)
    APPEND_DESCRIPTION("in the Elven Halls");
  else if (you.where_are_you == BRANCH_TOMB)
    APPEND_DESCRIPTION("in the Tomb");
  else if (you.where_are_you == BRANCH_SWAMP)
    APPEND_DESCRIPTION("in the Swamp");
  else {
    if (you.your_level == -1)
      APPEND_DESCRIPTION("You escaped");
    else {
      APPEND_DESCRIPTION("on level ");

      char st_prn[20];
      Itoa(you.your_level + 1, st_prn, 10);
      APPEND_DESCRIPTION(st_prn);
    }
  }

  APPEND_DESCRIPTION(".");
  APPEND_DESCRIPTION(EOL);
} // end dump_location()

//---------------------------------------------------------------
//
// dump_religion
//
//---------------------------------------------------------------
static void dump_religion() {
  if (you.religion != GOD_NO_GOD) {
    APPEND_DESCRIPTION("You worship ");
    APPEND_DESCRIPTION(god_name(you.religion, false));
    APPEND_DESCRIPTION(".");
    APPEND_DESCRIPTION(EOL);

    if (!player_under_penance()) {
      if (you.religion != GOD_XOM) { // Xom doesn't care
        APPEND_DESCRIPTION(god_name(you.religion, false));
        APPEND_DESCRIPTION(" is ");
        APPEND_DESCRIPTION((you.piety <= 5)     ? "displeased"
                           : (you.piety <= 20)  ? "noncommittal"
                           : (you.piety <= 40)  ? "pleased with you"
                           : (you.piety <= 70)  ? "most pleased with you"
                           : (you.piety <= 100) ? "greatly pleased with you"
                           : (you.piety <= 130) ? "extremely pleased with you"
                                                : "exalted by your worship");
        APPEND_DESCRIPTION(".");
        APPEND_DESCRIPTION(EOL);
      }
    } else {
      APPEND_DESCRIPTION(god_name(you.religion, false));
      APPEND_DESCRIPTION(" is demanding penance.");
      APPEND_DESCRIPTION(EOL);
    }
  }
} // end dump_religion()

//---------------------------------------------------------------
//
// dump_inventory
//
//---------------------------------------------------------------
static void dump_inventory(bool show_prices) {
  int i, j;
  char temp_id[4][50];

  // std::string text2;

  for (i = 0; i < 4; i++) {
    for (j = 0; j < 50; j++) {
      temp_id[i][j] = 1;
    }
  }

  char st_pass[ITEMNAME_SIZE] = "";
  int inv_class2[OBJ_GOLD];
  int inv_count = 0;
  char tmp_quant[20];

  for (i = 0; i < OBJ_GOLD; i++) {
    inv_class2[i] = 0;
  }

  for (i = 0; i < ENDOFPACK; i++) {
    if (is_valid_item(you.inv[i])) {
      // adds up number of each class in invent.
      inv_class2[you.inv[i].base_type]++;
      inv_count++;
    }
  }

  if (!inv_count) {
    APPEND_DESCRIPTION("You aren't carrying anything.");
    APPEND_DESCRIPTION(EOL);
  } else {
    APPEND_DESCRIPTION("  Inventory:");
    APPEND_DESCRIPTION(EOL);

    for (i = 0; i < OBJ_GOLD; i++) {
      if (inv_class2[i] != 0) {
        switch (i) {
        case OBJ_WEAPONS:
          APPEND_DESCRIPTION("Hand weapons");
          break;
        case OBJ_MISSILES:
          APPEND_DESCRIPTION("Missiles");
          break;
        case OBJ_ARMOUR:
          APPEND_DESCRIPTION("Armour");
          break;
        case OBJ_WANDS:
          APPEND_DESCRIPTION("Magical devices");
          break;
        case OBJ_FOOD:
          APPEND_DESCRIPTION("Comestibles");
          break;
        case OBJ_SCROLLS:
          APPEND_DESCRIPTION("Scrolls");
          break;
        case OBJ_JEWELLERY:
          APPEND_DESCRIPTION("Jewellery");
          break;
        case OBJ_POTIONS:
          APPEND_DESCRIPTION("Potions");
          break;
        case OBJ_BOOKS:
          APPEND_DESCRIPTION("Books");
          break;
        case OBJ_STAVES:
          APPEND_DESCRIPTION("Magical staves");
          break;
        case OBJ_ORBS:
          APPEND_DESCRIPTION("Orbs of Power");
          break;
        case OBJ_MISCELLANY:
          APPEND_DESCRIPTION("Miscellaneous");
          break;
        case OBJ_CORPSES:
          APPEND_DESCRIPTION("Carrion");
          break;

        default:
          DEBUGSTR("Bad item class");
        }
        APPEND_DESCRIPTION(EOL);

        for (j = 0; j < ENDOFPACK; j++) {
          if (is_valid_item(you.inv[j]) && you.inv[j].base_type == i) {
            APPEND_DESCRIPTION(" ");

            in_name(j, DESC_INVENTORY_EQUIP, st_pass, false);
            APPEND_DESCRIPTION(st_pass);

            inv_count--;

            if (show_prices) {
              APPEND_DESCRIPTION(" (");

              Itoa(item_value(you.inv[j], temp_id, true), tmp_quant, 10);

              APPEND_DESCRIPTION(tmp_quant);
              APPEND_DESCRIPTION(" gold)");
            }

            if (is_dumpable_artifact(you.inv[j], Options.verbose_dump)) {
              // text2 =
              //     get_item_description(you.inv[j], Options.verbose_dump,
              //     true);
              // APPEND_DESCRIPTION(munge_description(text2));

              get_item_description(you.inv[j], Options.verbose_dump, true);

            } else {
              APPEND_DESCRIPTION(EOL);
            }
          }
        }
      }
    }
  }
} // end dump_inventory()

//---------------------------------------------------------------
//
// dump_skills
//
//---------------------------------------------------------------
static void dump_skills() {
  char tmp_quant[20];

  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION("   Skills:");
  APPEND_DESCRIPTION(EOL);

  for (unsigned char i = 0; i < 50; i++) {
    if (you.skills[i] > 0) {
      APPEND_DESCRIPTION((you.skills[i] == 27)     ? " * "
                         : (you.practise_skill[i]) ? " + "
                                                   : " - ");

      APPEND_DESCRIPTION("Level ");
      Itoa(you.skills[i], tmp_quant, 10);
      APPEND_DESCRIPTION(tmp_quant);
      APPEND_DESCRIPTION(" ");
      APPEND_DESCRIPTION(skill_name(i));
      APPEND_DESCRIPTION(EOL);
    }
  }

  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION(EOL);
} // end dump_skills()

//---------------------------------------------------------------
//
// Return string of the i-th spell type, with slash if required
//
//---------------------------------------------------------------
static char *spell_type_name(int spell_class, bool slash) {
  static char ret[32];
  char *ptr = ret;

  if (slash) {
    ret[0] = '/';
    ptr++;
  }

  strcpy(ret, spelltype_name(spell_class));
  return (ret);
} // end spell_type_name()

//---------------------------------------------------------------
//
// dump_spells
//
//---------------------------------------------------------------
static void dump_spells() {
  char tmp_quant[20];

  // This array helps output the spell types in the traditional order.
  // this can be tossed as soon as I reorder the enum to the traditional order
  // {dlb}
  const int spell_type_index[] = {SPTYP_HOLY,        SPTYP_POISON,
                                  SPTYP_FIRE,        SPTYP_ICE,
                                  SPTYP_EARTH,       SPTYP_AIR,
                                  SPTYP_CONJURATION, SPTYP_ENCHANTMENT,
                                  SPTYP_DIVINATION,  SPTYP_TRANSLOCATION,
                                  SPTYP_SUMMONING,   SPTYP_TRANSMIGRATION,
                                  SPTYP_NECROMANCY,  0};

  int spell_levels = player_spell_levels();

  if (spell_levels == 1)
    APPEND_DESCRIPTION("You have one spell level left.");
  else if (spell_levels == 0)
    APPEND_DESCRIPTION("You cannot memorise any spells.");
  else {
    APPEND_DESCRIPTION("You have ");
    Itoa(spell_levels, tmp_quant, 10);
    APPEND_DESCRIPTION(tmp_quant);
    APPEND_DESCRIPTION(" spell levels left.");
  }

  APPEND_DESCRIPTION(EOL);

  if (!you.spell_no) {
    APPEND_DESCRIPTION("You don't know any spells.");
    APPEND_DESCRIPTION(EOL);

  } else {
    APPEND_DESCRIPTION("You know the following spells:" EOL);
    APPEND_DESCRIPTION(EOL);

    APPEND_DESCRIPTION(
        "  Your Spells                       Type                  Success ");
    APPEND_DESCRIPTION("  Level" EOL);

    for (int j = 0; j < 52; j++) {
      const char letter = index_to_letter(j);
      const int spell = get_spell_by_letter(letter);

      if (spell != SPELL_NO_SPELL) {
        // std::string spell_line = " ";
        APPEND_DESCRIPTION(" ");

        char strng[2];
        strng[0] = letter;
        strng[1] = '\0';

        APPEND_DESCRIPTION(strng);
        APPEND_DESCRIPTION(" - ");
        APPEND_DESCRIPTION(spell_title(spell));

        // for (int i = spell_line.length(); i < 34; i++) {
        //   APPEND_DESCRIPTION(" ");
        // }
        APPEND_DESCRIPTION("$");

        bool already = false;

        for (int i = 0; spell_type_index[i] != 0; i++) {
          if (spell_typematch(spell, spell_type_index[i])) {
            APPEND_DESCRIPTION(spell_type_name(spell_type_index[i], already));
            already = true;
          }
        }

        // for (int i = spell_line.length(); i < 58; i++) {
        //   spell_line += ' ';
        // }
        APPEND_DESCRIPTION("$");

        int fail_rate = spell_fail(spell);

        APPEND_DESCRIPTION((fail_rate == 100) ? "Useless"
                           : (fail_rate > 90) ? "Terrible"
                           : (fail_rate > 80) ? "Cruddy"
                           : (fail_rate > 70) ? "Bad"
                           : (fail_rate > 60) ? "Very Poor"
                           : (fail_rate > 50) ? "Poor"
                           : (fail_rate > 40) ? "Fair"
                           : (fail_rate > 30) ? "Good"
                           : (fail_rate > 20) ? "Very Good"
                           : (fail_rate > 10) ? "Great"
                           : (fail_rate > 0)  ? "Excellent"
                                              : "Perfect");

        // for (int i = spell_line.length(); i < 70; i++)
        //   spell_line += ' ';
        APPEND_DESCRIPTION("$");

        Itoa((int)spell_difficulty(spell), tmp_quant, 10);
        APPEND_DESCRIPTION(tmp_quant);
        APPEND_DESCRIPTION(EOL);

        // APPEND_DESCRIPTION(spell_line.c_str());
      }
    }
  }
} // end dump_spells()

//---------------------------------------------------------------
//
// dump_mutations
//
//---------------------------------------------------------------
static void dump_mutations() {
  // Can't use how_mutated() here, as it doesn't count demonic powers
  int xz = 0;

  for (int xy = 0; xy < 100; xy++) {
    if (you.mutation[xy] > 0)
      xz++;
  }

  if (xz > 0) {
    APPEND_DESCRIPTION("");
    APPEND_DESCRIPTION(EOL);
    APPEND_DESCRIPTION("           Mutations & Other Weirdness");
    APPEND_DESCRIPTION(EOL);

    for (int j = 0; j < 100; j++) {
      if (you.mutation[j]) {
        if (you.demon_pow[j] > 0)
          APPEND_DESCRIPTION("* ");

        APPEND_DESCRIPTION(mutation_name(j, -1));
        APPEND_DESCRIPTION(EOL);
      }
    }
  }
} // end dump_mutations()

#if MAC
#pragma mark -
#endif

// ========================================================================
//      Public Functions
// ========================================================================

//---------------------------------------------------------------
//
// dump_char
//
// Creates a disk record of a character. Returns true if the
// character was successfully saved.
//
//---------------------------------------------------------------
bool dump_char(const char fname[30], bool show_prices) // $$$ a try block?
{
  describe_text[0] = '\0';
  describe_len = 0;

  bool succeeded = false;

  // std::string text;
  // start with enough room for 100 80 character lines
  // text.reserve(100 * 80);

  APPEND_DESCRIPTION(" Dungeon Crawl version " VERSION " character file.");
  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION(EOL);

  dump_stats();
  dump_location();
  dump_religion();

  switch (you.burden_state) {
  case BS_OVERLOADED:
    APPEND_DESCRIPTION("You are overloaded with stuff.");
    APPEND_DESCRIPTION(EOL);
    break;
  case BS_ENCUMBERED:
    APPEND_DESCRIPTION("You are encumbered.");
    APPEND_DESCRIPTION(EOL);
    break;
  }

  APPEND_DESCRIPTION("You are ");

  APPEND_DESCRIPTION((you.hunger <= 1000)   ? "starving"
                     : (you.hunger <= 2600) ? "hungry"
                     : (you.hunger < 7000)  ? "not hungry"
                     : (you.hunger < 11000) ? "full"
                                            : "completely stuffed");

  APPEND_DESCRIPTION(".");
  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION(EOL);

  if (you.attribute[ATTR_TRANSFORMATION]) {
    switch (you.attribute[ATTR_TRANSFORMATION]) {
    case TRAN_SPIDER:
      APPEND_DESCRIPTION("You are in spider-form.");
      break;
    case TRAN_BLADE_HANDS:
      APPEND_DESCRIPTION("Your hands are blades.");
      break;
    case TRAN_STATUE:
      APPEND_DESCRIPTION("You are a stone statue.");
      break;
    case TRAN_ICE_BEAST:
      APPEND_DESCRIPTION("You are a creature of crystalline ice.");
      break;
    case TRAN_DRAGON:
      APPEND_DESCRIPTION("You are a fearsome dragon!");
      break;
    case TRAN_LICH:
      APPEND_DESCRIPTION("You are in lich-form.");
      break;
    case TRAN_SERPENT_OF_HELL:
      APPEND_DESCRIPTION("You are a huge, demonic serpent!");
      break;
    case TRAN_AIR:
      APPEND_DESCRIPTION("You are a cloud of diffuse gas.");
      break;
    }

    APPEND_DESCRIPTION(EOL);
    APPEND_DESCRIPTION(EOL);
  }

  dump_inventory(show_prices);

  char tmp_quant[20];

  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION(EOL);
  APPEND_DESCRIPTION(" You have ");
  Itoa(you.exp_available, tmp_quant, 10);
  APPEND_DESCRIPTION(tmp_quant);
  APPEND_DESCRIPTION(" experience left.");

  dump_skills();
  dump_spells();
  dump_mutations();

  char file_name[kPathLen] = "\0";

  if (SysEnv.crawl_dir)
    strncpy(file_name, SysEnv.crawl_dir, kPathLen);

  strncat(file_name, fname, kPathLen);

  if (strcmp(fname, "morgue.txt") != 0)
    strncat(file_name, ".txt", kPathLen);

  FILE *handle = NULL; // fopen(file_name, "wb");

#if DEBUG_DIAGNOSTICS
  strcpy(info, "File name: ");
  strcat(info, file_name);
  mpr(info, MSGCH_DIAGNOSTICS, 0);
#endif

  if (handle != NULL) {
    // size_t begin = 0;
    // size_t end = text.find(EOL);

    // while (end != std::string::npos) {
    //   end += strlen(EOL);

    //   size_t len = end - begin;

    //   if (len > 80)
    //     len = 80;

    //   fwrite(text.c_str() + begin, len, 1, handle);

    //   begin = end;
    //   end = text.find(EOL, end);
    // }

    fclose(handle);
    succeeded = true;
  } else
    mpr("Error opening file.", 0, 0);

  return (succeeded);
} // end dump_char()
