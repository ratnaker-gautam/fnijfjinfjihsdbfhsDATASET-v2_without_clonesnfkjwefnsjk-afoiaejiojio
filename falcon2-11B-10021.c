//Falcon2-11B DATASET v1.0 Category: Maze Route Finder ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_ROWS 10
#define MAX_COLS 10

int maze[MAX_ROWS][MAX_COLS];
int start[2];
int end[2];
int path[MAX_ROWS][MAX_COLS];

void init_maze() {
    int i, j;
    
    for (i = 0; i < MAX_ROWS; i++) {
        for (j = 0; j < MAX_COLS; j++) {
            maze[i][j] = -1;
        }
    }
    
    start[0] = 0;
    start[1] = 0;
    end[0] = MAX_ROWS - 1;
    end[1] = MAX_COLS - 1;
}

void print_maze() {
    int i, j;
    
    printf("+---+---+---+---+---+---+---+---+\n");
    
    for (i = 0; i < MAX_ROWS; i++) {
        printf("| ");
        for (j = 0; j < MAX_COLS; j++) {
            if (maze[i][j] == -1)
                printf(" %d ", maze[i][j]);
            else
                printf(" X ");
        }
        printf("|\n");
        
        if (i!= MAX_ROWS - 1)
            printf("+---+---+---+---+---+---+---+---+\n");
    }
    
    printf("+---+---+---+---+---+---+---+---+\n");
}

int valid_move(int x, int y) {
    int i, j;
    
    if (x < 0 || x >= MAX_ROWS || y < 0 || y >= MAX_COLS)
        return 0;
    
    for (i = -1; i < 2; i++) {
        for (j = -1; j < 2; j++) {
            if (i == 0 && j == 0)
                continue;
            
            if (maze[x + i][y + j]!= -1)
                return 0;
        }
    }
    
    return 1;
}

void find_path() {
    int i, j;
    
    path[start[0]][start[1]] = 1;
    
    while (1) {
        int x = start[0];
        int y = start[1];
        
        if (x == end[0] && y == end[1])
            break;
        
        for (i = -1; i < 2; i++) {
            for (j = -1; j < 2; j++) {
                if (i == 0 && j == 0)
                    continue;
                
                if (valid_move(x + i, y + j)) {
                    maze[x + i][y + j] = path[x][y] + 1;
                    
                    if (i == 0 && j == 0)
                        path[x + i][y + j] = path[x][y] + 1;
                    else
                        path[x + i][y + j] = 1;
                    
                    x += i;
                    y += j;
                }
            }
        }
        
        start[0] = x;
        start[1] = y;
    }
}

int main() {
    init_maze();
    
    print_maze();
    
    find_path();
    
    print_maze();
    
    return 0;
}