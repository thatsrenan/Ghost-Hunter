#ifndef SCORE_H
#define SCORE_H

#include "map.h"

struct score {
    int score;
    int win;
    int movements;
    int got_pill;
};

typedef struct score SCORE;

void calc_score(SCORE* score);
void score_got_pill(SCORE* score);
void score_moved(SCORE* score);
void score_win(SCORE* score);
void show_score(SCORE* score);

void init_score(SCORE* score);

#endif