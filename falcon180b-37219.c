//Falcon-180B DATASET v1.0 Category: Terminal Based Game ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 20
#define COLS 10

void print_maze(char maze[ROWS][COLS]) {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            printf("%c", maze[i][j]);
        }
        printf("\n");
    }
}

void generate_maze(char maze[ROWS][COLS]) {
    for(int i=0; i<ROWS; i++) {
        for(int j=0; j<COLS; j++) {
            maze[i][j] = rand()%2? '.' : '#';
        }
    }
}

int main() {
    srand(time(NULL));

    char maze[ROWS][COLS];
    generate_maze(maze);

    int player_x = 0;
    int player_y = 0;

    while(1) {
        system("clear");
        print_maze(maze);

        char key;
        scanf("%c", &key);

        switch(key) {
            case 'w':
                if(player_y > 0 && maze[player_y-1][player_x] == '.') {
                    player_y--;
                }
                break;
            case's':
                if(player_y < ROWS-1 && maze[player_y+1][player_x] == '.') {
                    player_y++;
                }
                break;
            case 'a':
                if(player_x > 0 && maze[player_y][player_x-1] == '.') {
                    player_x--;
                }
                break;
            case 'd':
                if(player_x < COLS-1 && maze[player_y][player_x+1] == '.') {
                    player_x++;
                }
                break;
            default:
                break;
        }

        if(maze[player_y][player_x] == '#') {
            printf("You hit a wall!\n");
        } else if(maze[player_y][player_x] == 'E') {
            printf("You found the exit!\n");
            return 0;
        }
    }

    return 0;
}