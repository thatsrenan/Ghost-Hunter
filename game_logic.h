#ifndef GAME_LOGIC_H
#define GAME_LOGIC_H

#include "map.h"
#include "score.h"

#define UP 'w'
#define DOWN 's'
#define LEFT 'a'
#define RIGHT 'd'
#define BOMB 'b'

// Game state (extern declarations)
extern MAP map;
extern POSITION hero;
extern int has_pill;

// Core game functions
void run_game(SCORE* score);
void reset_game(SCORE* score);
int game_over();
void move_hero(char direction, SCORE* score);
void move_ghosts();
void explode_pill();

// Game mechanics
int where_ghost_goes(int current_x, int current_y, int* dest_x, int* dest_y);
int is_direction(char direction);
void explode_pill_direction(int x, int y, int delta_x, int delta_y, int quantity);

#endif