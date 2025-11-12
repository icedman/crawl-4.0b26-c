/*
 *  File:       newgame.cc
 *  Summary:    Functions used when starting a new game.
 *  Written by: Linley Henzell
 *
 *  Change History (most recent first):
 *
 *               <1>     -/--/--        LRH             Created
 */

#ifndef NEWGAME_H
#define NEWGAME_H

#include "externs.h"

// last updated 12may2000 {dlb}
/* ***********************************************************************
 * called from: acr
 * *********************************************************************** */
// bool new_game();
void new_game(int, void *);

int give_first_conjuration_book();

#endif
