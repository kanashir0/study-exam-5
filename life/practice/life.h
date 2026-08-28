#ifndef LIFE_H
#define LIFE_H

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>

int **create_board(int h, int w);
void free_board(int **b, int h);
void print_board(int **b, int h, int w);
int **update_board(int **b, int h, int w);
void read_input(int **b, int h, int w);
int count_neighbors(int **b, int h, int w, int x, int y);

#endif