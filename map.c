#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "map.h"

void copy_map(MAP* destination, MAP* source) {
    destination->rows = source->rows;
    destination->columns = source->columns;

    allocate_map(destination);
    for (int i = 0; i < source->rows; i++) {
        strcpy(destination->matrix[i], source->matrix[i]);
    }
}

void move_on_map(MAP* map, int source_x, int source_y, 
    int dest_x, int dest_y, char character) {
        map->matrix[dest_x][dest_y] = character;
        map->matrix[source_x][source_y] = EMPTY;
}

int is_empty(MAP* map, int x, int y) {
    return map->matrix[x][y] == EMPTY;
}

int is_valid(MAP* map, int x, int y) {
    if (x < 0 || y < 0) return 0;
    if (x >= map->rows) return 0;
    if (y >= map->columns) return 0;
    return 1;
}

int can_walk(MAP* map, char character, int x, int y) {
    return is_valid(map, x, y) && !is_wall(map, x, y) && !is_character(map, character, x, y);
}

int find_on_map(MAP* map, POSITION* pos, char character) {
    for (int i = 0; i < map->rows; i++) {
        for (int j = 0; j < map->columns; j++) {
            if (map->matrix[i][j] == character) {
                pos->x = i;
                pos->y = j;
                return 1;
            }
        }
    }
    return 0;
}

int is_wall(MAP* map, int x, int y) {
    return map->matrix[x][y] == HORIZONTAL_WALL || map->matrix[x][y] == VERTICAL_WALL;  
}

int is_character(MAP* map, char character, int x, int y) {
    return map->matrix[x][y] == character;
}

void read_map(MAP* map) {
    FILE* file = fopen("map.txt", "r");
    if (file == NULL) {
        perror("Error reading map");
        exit(EXIT_FAILURE);
    }

    if (fscanf(file, "%d %d", &(map->rows), &(map->columns)) != 2) {
        fprintf(stderr, "Invalid map format\n");
        fclose(file);
        exit(EXIT_FAILURE);
    }

    allocate_map(map);

    for (int i = 0; i < map->rows; i++) {
        if (fscanf(file, "%s", map->matrix[i]) != 1) {
            fprintf(stderr, "Error reading map line %d\n", i);
            fclose(file);
            exit(EXIT_FAILURE);
        }
    }

    fclose(file);
}

void allocate_map(MAP* map) {
    map->matrix = malloc(sizeof(char*) * map->rows);
    for (int i = 0; i < map->rows; i++) {
        map->matrix[i] = malloc(sizeof(char*) * (map->columns + 1));
    }
}

void free_map(MAP* map) {
    for (int i = 0; i < map->rows; i++) {
        free(map->matrix[i]);
    }
    free(map->matrix);
}

void print_map(MAP* map) {
    for (int i = 0; i < map->rows; i++) {
        printf("%s\n", map->matrix[i]);
    }
}