#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game_logic.h"
#include "map.h"
#include "score.h"
#include "ui.h"

#define MAX_GHOST_ATTEMPTS 10
#define EXPLOSION_RADIUS 3

MAP map;
POSITION hero;

int has_pill = 0;

int where_ghost_goes(int current_x, int current_y, int* dest_x, int* dest_y) {
    int options[4][2] = {
        {current_x + 1, current_y},
        {current_x - 1, current_y},
        {current_x, current_y + 1},
        {current_x, current_y - 1}
    };

    for (int i = 0; i < 10; i++) {
        int position = rand() % 4;
    
        if (can_walk(&map, GHOST, options[position][0], options[position][1])) {
            *dest_x = options[position][0];
            *dest_y = options[position][1];
            return 1;
        }
    }
    return 0;
}

void move_ghosts() {
    MAP copy;
    copy_map(&copy, &map);

    for (int i = 0; i < map.rows; i++) {
        for (int j = 0; j < map.columns; j++) {
            if (copy.matrix[i][j] == GHOST) {
                int dest_x, dest_y;
                if (where_ghost_goes(i, j, &dest_x, &dest_y)) {
                    // Check if moving to hero position (game over condition)
                    if (map.matrix[dest_x][dest_y] == HERO) {
                        // Handle game over
                    }
                    move_on_map(&map, i, j, dest_x, dest_y, GHOST);
                }
            }
        }
    }
    free_map(&copy);
}

int game_over() {
    POSITION pos;
    int hero_on_map = find_on_map(&map, &pos, HERO);
    int ghosts_on_map = find_on_map(&map, &pos, GHOST);

    return !hero_on_map || !ghosts_on_map;
}

int is_direction(char direction) {
    return direction == 'w' || direction == 'a' || direction == 's' || direction == 'd';
}

void move_hero(char direction, SCORE* score) {
    if (!is_direction(direction)) {
        return;
    }

    int next_x = hero.x;
    int next_y = hero.y;

    switch(direction) {
        case UP:
            next_x--;
            break;
        case LEFT:
            next_y--;
            break;
        case DOWN:
            next_x++;
            break;
        case RIGHT:
            next_y++;
            break;
    }
    
    if (!can_walk(&map, HERO, next_x, next_y))
        return;

    if (is_character(&map, GHOST, next_x, next_y)) {
        //GAME OVER;
        move_on_map(&map, next_x, next_y, hero.x, hero.y, GHOST);
        return;
    } else if (is_character(&map, PILL, next_x, next_y)) {
        has_pill++;
        score_got_pill(score);
    }

    move_on_map(&map, hero.x, hero.y, next_x, next_y, HERO);
    hero.x = next_x;
    hero.y = next_y;
    score_moved(score);

}

void explode_pill() {
    explode_pill_direction(hero.x, hero.y, 0, 1, 3);
    explode_pill_direction(hero.x, hero.y, 0, -1, 3);
    explode_pill_direction(hero.x, hero.y, 1, 0, 3);
    explode_pill_direction(hero.x, hero.y, -1, 0, 3);
}

void explode_pill_direction(int x, int y, int delta_x, int delta_y, int quantity) {
    if (quantity == 0) return;

    int new_x = x + delta_x;
    int new_y = y + delta_y;

    if (!is_valid(&map, new_x, new_y)) return;
    if (is_wall(&map, new_x, new_y)) return;
    
    map.matrix[new_x][new_y] = EMPTY;
    explode_pill_direction(new_x, new_y, delta_x, delta_y, quantity - 1);
}

void reset_game(SCORE* score) {
    has_pill = 0;

    init_score(score);

    if (map.matrix != NULL) {
        free_map(&map);
    }

    map.matrix = NULL;
    map.rows = 0;
    map.columns = 0;
}

void run_game(SCORE* score) {

    reset_game(score);
    
    read_map(&map);    
    find_on_map(&map, &hero, HERO);

    do {
        clear_screen();
        print_has_pill(has_pill);
        print_map(&map);

        char command;
        printf("Movement: ");
        scanf(" %c", &command);

        move_hero(command, score);

        if (command == BOMB) {
            if (has_pill > 0) {
                explode_pill();
                has_pill--;
            } else {
                printf("No pill available...\n");
            }
        }

        move_ghosts();
    
    } while (!game_over());

    clear_screen();

    print_map(&map);
    show_result(score);

    free_map(&map);
    press_enter_to("go back to Main Menu");
}