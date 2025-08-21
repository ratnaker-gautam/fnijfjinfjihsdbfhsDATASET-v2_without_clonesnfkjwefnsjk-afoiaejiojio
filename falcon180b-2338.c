//Falcon-180B DATASET v1.0 Category: Maze Route Finder ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 50

int maze[MAX_SIZE][MAX_SIZE];
int start_x, start_y, end_x, end_y;

void generate_maze() {
    int i, j;
    for(i = 0; i < MAX_SIZE; i++) {
        for(j = 0; j < MAX_SIZE; j++) {
            maze[i][j] = rand() % 2;
        }
    }
    start_x = rand() % MAX_SIZE;
    start_y = rand() % MAX_SIZE;
    end_x = rand() % MAX_SIZE;
    end_y = rand() % MAX_SIZE;
    while(maze[start_x][start_y] == 1) {
        start_x = rand() % MAX_SIZE;
        start_y = rand() % MAX_SIZE;
    }
    while(maze[end_x][end_y] == 1) {
        end_x = rand() % MAX_SIZE;
        end_y = rand() % MAX_SIZE;
    }
    maze[start_x][start_y] = 2;
    maze[end_x][end_y] = 3;
}

void print_maze() {
    int i, j;
    for(i = 0; i < MAX_SIZE; i++) {
        for(j = 0; j < MAX_SIZE; j++) {
            if(maze[i][j] == 1) {
                printf("X");
            } else if(maze[i][j] == 2) {
                printf("S");
            } else if(maze[i][j] == 3) {
                printf("E");
            } else {
                printf(".");
            }
        }
        printf("\n");
    }
}

int find_route() {
    int x = start_x;
    int y = start_y;
    maze[x][y] = 4;
    int dir[4][2] = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};
    int next_x, next_y;
    while(x!= end_x || y!= end_y) {
        int count = 0;
        for(int i = 0; i < 4; i++) {
            next_x = x + dir[i][0];
            next_y = y + dir[i][1];
            if(next_x >= 0 && next_x < MAX_SIZE && next_y >= 0 && next_y < MAX_SIZE && maze[next_x][next_y] == 0) {
                count++;
                if(count == 1 && rand() % 2 == 0) {
                    x = next_x;
                    y = next_y;
                    maze[x][y] = 4;
                    break;
                }
            }
        }
        if(count == 0) {
            return -1;
        }
    }
    return 0;
}

int main() {
    generate_maze();
    print_maze();
    int result = find_route();
    if(result == 0) {
        printf("Route found!\n");
    } else {
        printf("No route found.\n");
    }
    return 0;
}