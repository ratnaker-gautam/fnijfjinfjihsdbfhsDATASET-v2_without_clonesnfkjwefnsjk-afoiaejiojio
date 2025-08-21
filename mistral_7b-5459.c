//MISTRAL-7B DATASET v1.0 Category: Sudoku solver ; Style: Cryptic
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>
#define SZ 9

typedef struct { int num; bool v, h, d, d9[9]; } cell;

void print_sudoku(cell grid[SZ][SZ]) {
    int i, j;
    for (i = 0; i < SZ; i++) {
        for (j = 0; j < SZ; j++) {
            printf("%c ", i < 9 && j % 3 || i % 3 || j == SZ - 1 ? (grid[i][j].num ? (char)grid[i][j].num + '0' : '.') : ' ');
            if (j == SZ - 1) putchar('\n');
        }
    }
}

bool valid(int x, int y, int num, cell grid[SZ][SZ]) {
    int i;
    for (i = 0; i < 9; i++)
        if (grid[x][i].num == num || grid[i][y].num == num) return false;
    x -= x % 3; y -= y % 3;
    for (i = x; i < x + 3; i++)
        for (int j = y; j < y + 3; j++)
            if (grid[i][j].num == num) return false;
    return true;
}

bool solve(cell grid[SZ][SZ], int x, int y) {
    if (x > SZ - 1 || y > SZ) return true;
    if (grid[x][y].num) return solve(grid, x, y + 1);
    for (int i = 1; i < 10; i++) {
        if (valid(x, y, i, grid)) {
            grid[x][y].num = i;
            if (solve(grid, x, y + 1)) return true;
            grid[x][y].num = 0;
        }
    }
    return false;
}

int main() {
    cell grid[SZ][SZ];
    int i, j;
    memset(grid, 0, sizeof(grid));

    char str[SZ * SZ + 1];
    fgets(str, sizeof(str), stdin);

    for (i = 0, j = 0; i < SZ * SZ; i++) {
        if (str[i] == '\n') { i = i + SZ; continue; }
        if (str[i] == '.') continue;
        grid[j / SZ][j % SZ].v = true;
        grid[j / SZ][j % SZ].num = str[i] - '0';
        j++;
    }

    if (solve(grid, 0, 0)) print_sudoku(grid);
    else puts("No solution!");

    return 0;
}