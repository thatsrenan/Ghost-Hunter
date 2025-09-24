#ifndef MAP_H
#define MAP_H

#define HERO '@'
#define EMPTY '.'
#define GHOST 'G'
#define VERTICAL_WALL '|'
#define HORIZONTAL_WALL '-'
#define PILL 'P'

struct map {
    char** matrix;
    int rows;
    int columns;
};

typedef struct map MAP;

struct position {
    int x;
    int y;
};

typedef struct position POSITION;

void allocate_map(MAP* map);
void read_map(MAP* map);
void free_map(MAP* map);
int find_on_map(MAP* map, POSITION* pos, char character);

int is_valid(MAP* map, int x, int y);
int is_empty(MAP* map, int x, int y);

void move_on_map(MAP* map, int source_x, int source_y, 
                 int dest_x, int dest_y, char character); 

void copy_map(MAP* destination, MAP* source);

int can_walk(MAP* map, char character, int x, int y);
int is_wall(MAP* map, int x, int y);
int is_character(MAP* map, char character, int x, int y);

#endif