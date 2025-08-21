//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define R 0
#define L 1
#define U 2
#define D 3

void print_map(int map[4][4]) {
    for(int i=0; i<4; i++) {
        for(int j=0; j<4; j++) {
            if(map[i][j] == 0) {
                printf(" ");
            } else {
                printf("#");
            }
        }
        printf("\n");
    }
}

void print_player(int player_x, int player_y) {
    printf("@");
}

int move(int map[4][4], int player_x, int player_y, int direction) {
    switch(direction) {
        case R:
            if(player_x < 3 && map[player_x+1][player_y] == 0) {
                return 1;
            }
            break;
        case L:
            if(player_x > 0 && map[player_x-1][player_y] == 0) {
                return 1;
            }
            break;
        case U:
            if(player_y > 0 && map[player_x][player_y-1] == 0) {
                return 1;
            }
            break;
        case D:
            if(player_y < 3 && map[player_x][player_y+1] == 0) {
                return 1;
            }
            break;
    }
    return 0;
}

int main() {
    srand(time(NULL));
    int map[4][4] = {{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,0}};
    int player_x = 0;
    int player_y = 0;
    int game_over = 0;
    int score = 0;

    while(!game_over) {
        system("clear");
        print_map(map);
        print_player(player_x, player_y);
        printf("Score: %d\n", score);

        if(move(map, player_x, player_y, R)) {
            player_x++;
        } else if(move(map, player_x, player_y, L)) {
            player_x--;
        } else if(move(map, player_x, player_y, U)) {
            player_y++;
        } else if(move(map, player_x, player_y, D)) {
            player_y--;
        } else {
            game_over = 1;
        }

        if(game_over) {
            printf("Game Over!\n");
            printf("Your score is: %d\n", score);
            break;
        } else {
            score++;
        }
    }

    return 0;
}