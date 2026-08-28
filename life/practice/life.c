#include "life.h"

int **create_board(int h, int w)
{
    int **b;
    int i;

    b = calloc(h, sizeof(int *));
    i = 0;
    while (i < h)
    {
        b[i] = calloc(w, sizeof(int));
        i++;
    }
    return (b);
}

void free_board(int **b, int h)
{
    int i;

    i = 0;
    while (i < h)
    {
        free(b[i]);
        i++;
    }
    free(b);
}

void print_board(int **b, int h, int w)
{
    int y;
    int x;

    y = 0;
    while (y < h)
    {
        x = 0;
        while (x < w)
        {
            if (b[y][x])
                putchar('0');
            else
                putchar(' ');
            x++;
        }
        putchar('\n');
        y++;
    }
}

void read_input(int **b, int h, int w)
{
    int x;
    int y;
    int draw;
    char c;

    x = 0;
    y = 0;
    draw = 0;
    while(read(0, &c, 1) > 0)
    {
        if (c == 'x')
            draw = !draw;
        else if (c == 'w' && y > 0)
            y--;
        else if (c == 'a' && x > 0)
            x--;
        else if (c == 's' && y < h - 1)
            y++;
        else if (c == 'd' && x < w - 1)
            x++;
        if (draw)
            b[y][x] = 1;
    }
}

int count_neighbors(int **b, int h, int w, int x, int y)
{
    int count;
    int i;
    int j;
    
    count = 0;
    i = -1;
    while (i <= 1)
    {
        j = -1;
        while (j <= 1)
        {
            if ((i || j) 
            && y + i >= 0 
            && y + i < h
            && x + j >= 0
            && x + j < w
            && b[y + i][x + j])
                count++;
            j++;
        }
        i++;
    }
    return (count);
}

int **update_board(int **b, int h, int w)
{
    int **new;
    int y;
    int x;
    int n;

    new = create_board(h, w);
    y = 0;
    while (y < h)
    {
        x = 0;
        while (x < w)
        {
            n = count_neighbors(b, h, w, x, y);
            if (b[y][x] && (n == 2 || n == 3))
                new[y][x] = 1;
            else if (!b[y][x] && n == 3)
                new[y][x] = 1;
            x++;
        }
        y++;
    }
    free_board(b, h);
    return (new);
}

int main(int ac, char **av)
{
    int **board;
    int h;
    int w;
    int it;
    int i;

    if (ac != 4)
        return (1);
    w = atoi(av[1]);
    h = atoi(av[2]);
    it = atoi(av[3]);
    if (w <= 0 || h <= 0 || it < 0)
        return (1);
    board = create_board(h, w);
    read_input(board, h, w);
    i = 0;
    while (i < it)
    {
        board = update_board(board, h, w);
        i++;
    }
    print_board(board, h, w);
    free_board(board, h);
    return (0);
}