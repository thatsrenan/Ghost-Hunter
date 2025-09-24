#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "game_logic.h"
#include "ui.h"
#include "score.h"

int main() {
    srand(time(0));
    int continue_playing = 1;
    SCORE score;

    while (continue_playing) {
        init_score(&score);
        print_main_menu();
        int awnser = get_menu_choice();

        switch (awnser) {
            case 1:
                run_game(&score);
                break;
            case 2:
                show_tutorial();
                break;
            case 3:
                continue_playing = 0;
                printf("\nThanks for playing! :)\n\n");
                break;
            default:
                printf("\nInvalid option, choose 1-3...\n");
        }
    }
    
    
    return 0;
}