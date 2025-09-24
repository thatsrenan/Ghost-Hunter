#ifndef UI_H
#define UI_H

#include "map.h"
#include "score.h"

// Main Menu Functions
void print_main_menu();
void show_tutorial();
int get_menu_choice();

// Screen Management
void clear_screen();
void clear_input_buffer();
void press_enter_to(const char* message);

// Game Display Functions
//void display_game_state();
void print_has_pill(int has_pill_flag);
void print_map(MAP* map);
void show_result(SCORE* score);

// Tutorial & Text Display
void print_section_header(const char* title);
void print_tutorial_menu();
void print_basic_concepts();
void print_movement_controls();
void print_pill_mechanic();
void print_ghost_behavior();
void print_complete_guide();

// Score Print
void show_score(SCORE* score);

#endif