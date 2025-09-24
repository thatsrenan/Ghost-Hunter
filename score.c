#include <stdio.h>
#include "map.h"
#include "game_logic.h"
#include "score.h"

void init_score(SCORE* score) {
    score->score = 0;
    score->win = 0;
    score->movements = 0;
    score->got_pill = 0;
}

void calc_score(SCORE* score) {
    int base_score = 0;

    if (score->win) {
        base_score += 1000;
    } else {
        base_score -= 500;
    }

    base_score -= score->movements * 10;
    
    base_score += score->got_pill * 100;

    score->score = base_score;
}

void score_got_pill(SCORE* score) {
    (*score).got_pill++;
}

void score_moved(SCORE* score) {
    (*score).movements++;
}

void score_win(SCORE* score) {
    (*score).win = 1;
}