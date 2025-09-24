#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ui.h"
#include "game_logic.h"
#include "score.h"

void print_main_menu() {
    clear_screen();
    print_section_header("GHOST HUNTER");
    printf("1 - PLAY GAME\n");
    printf("2 - HOW TO PLAY\n");
    printf("3 - EXIT\n");
    printf("Choose an option: ");
}

void print_tutorial_menu() {
    clear_screen();
    print_section_header("TUTORIAL MENU");
    printf("\n1 - Basic Concepts");
    printf("\n2 - Movement Controls");
    printf("\n3 - Pills to Bomb");
    printf("\n4 - Ghost Behavior");
    printf("\n5 - Complete Guide");
    printf("\n6 - Return to Main Menu");
    printf("\nAwnser: ");
}

void print_basic_concepts() {
    print_section_header("BASIC CONCEPTS");
    printf("@ = Hero (you)\n");
    printf("G = Ghosts (enemies)\n");
    printf("P = Pills (bomb power-ups)\n");
    printf("| - = Walls (cannot pass through)\n");
    printf(". = Empty space (safe to walk)\n");
}

void print_movement_controls() {
    print_section_header("MOVEMENT CONTROLS");
    printf("w + Enter = Move UP\n");
    printf("a + Enter = Move LEFT\n");
    printf("s + Enter = Move DOWN\n");
    printf("d + Enter = Move RIGHT\n");
    printf("b + Enter = Activate bomb (if you have pills)\n");
}

void print_pill_mechanic() {
    print_section_header("PILL");
    printf("b + Enter = BOMB (Destroy EVERYTHING in 4 directions)\n");
    printf("Run into a P to get the power to bomb!\n");
}

void print_ghost_behavior() {
    print_section_header("GHOST BEHAVIOR");
    printf("Your goal is to kill all ghosts!\n");
    printf("Don't let'em touch you, cause this will be your end...\n");
}

void print_complete_guide() {
    clear_screen();
    print_section_header("COMPLETE GUIDE");
    print_basic_concepts();
    print_movement_controls();
    print_pill_mechanic();
    print_ghost_behavior();
}

void show_tutorial() {
    int continue_tutorial = 1;
    while(continue_tutorial) {
        
        print_tutorial_menu();        

        int awnser = get_menu_choice();

        switch (awnser) {
            case 1:
                
                print_basic_concepts();
                press_enter_to("continue");

                break;

            case 2:
                
                print_movement_controls();
                press_enter_to("continue");

                break;

            case 3:
                
                print_pill_mechanic();
                press_enter_to("continue");

                break;

            case 4:
                
                print_ghost_behavior();
                press_enter_to("continue");

                break;
                
            case 5:
                
                print_complete_guide();
                press_enter_to("continue");

                break;

            case 6:
                continue_tutorial = 0;
                break;

            default:
                printf("\nInvalid option...\n");
        }
    }
}

int get_menu_choice() {
    int choice;
    while(1) {
        if (scanf("%d", &choice) == 1) {
            return choice;
        } else {
            printf("Invalid input.Please enter a number: ");
            while (getchar() != '\n');
        }
    }
}

void clear_screen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void press_enter_to(const char* mensagem) {
    printf("\nPress Enter to %s... ", mensagem);
    clear_input_buffer();
    getchar();
}

void print_has_pill(int has_pill_flag) {
    if (has_pill_flag > 0) {
        printf("Has pill: YES - %d\n", has_pill_flag);
    } else {
        printf("Has pill: NO\n");
    }
}

void show_result(SCORE* score) {
    POSITION pos;
    int hero_on_map = find_on_map(&map, &pos, HERO);
    int ghosts_on_map = find_on_map(&map, &pos, GHOST);
    
    if (!hero_on_map) {
        printf("\nGame Over! You were caught by a ghost!\n");
    } else if (!ghosts_on_map) {
        printf("\nCongratulations! You won! All ghosts have been eliminated!\n\n");
        score_win(score);
    } else {
        printf("\nGame ended for another reason.\n\n");
    }

    calc_score(score);
    show_score(score);
}

void print_section_header(const char* title) {
    printf("\n=== %s ===\n", title);
}

void show_score(SCORE* score) {
    print_section_header("SCORE");
    
    if (score->score >= 1000) {
        printf("%d POINTS!!!\n YOU GOT IT!!!\n", score->score);
        
    } else if (score->score >= 500) {
        printf("NICE! %d points! Keep beating it!\n", score->score);

    } else if (score->score >= 0) {
        printf("That's okay... %d points of learning, keep going!", score->score);

    } else {
        printf("%d points... In the Main Menu there's an option: 'HOW TO PLAY', hit that before playing...\n", score->score);

    }
}