//Falcon-180B DATASET v1.0 Category: Text-Based Adventure Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ROWS 10
#define COLS 20

int maze[ROWS][COLS];
int player_x, player_y;
int player_score = 0;

void generate_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            maze[i][j] = rand() % 2;
        }
    }
}

void draw_maze() {
    int i, j;
    for (i = 0; i < ROWS; i++) {
        for (j = 0; j < COLS; j++) {
            if (maze[i][j] == 1) {
                printf("#");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void move_player(int dir) {
    int new_x, new_y;
    switch (dir) {
        case 0: // Up
            new_y = player_y - 1;
            break;
        case 1: // Down
            new_y = player_y + 1;
            break;
        case 2: // Left
            new_x = player_x - 1;
            break;
        case 3: // Right
            new_x = player_x + 1;
            break;
    }
    if (maze[new_y][new_x] == 0) {
        player_x = new_x;
        player_y = new_y;
        player_score++;
    }
}

void game_over() {
    printf("Game over! Your score is %d.\n", player_score);
    exit(0);
}

int main() {
    srand(time(NULL));
    generate_maze();
    player_x = 0;
    player_y = 0;
    player_score = 0;

    while (1) {
        system("clear");
        draw_maze();
        printf("Score: %d\n", player_score);

        int choice;
        printf("Enter your move (0-3): ");
        scanf("%d", &choice);
        move_player(choice);

        if (player_x == COLS - 1 && player_y == ROWS - 1) {
            game_over();
        }
    }

    return 0;
}