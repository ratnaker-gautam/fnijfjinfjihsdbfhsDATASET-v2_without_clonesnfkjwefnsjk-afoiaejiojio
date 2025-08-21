//Falcon-180B DATASET v1.0 Category: Game ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    srand(time(NULL));
    int maze[10][10];
    int playerx = 0;
    int playery = 0;
    int score = 0;
    int gameover = 0;

    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            maze[i][j] = rand() % 2;
        }
    }

    while (!gameover) {
        system("clear");
        printf("Score: %d\n", score);
        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                if (maze[i][j] == 1) {
                    printf("#");
                } else {
                    printf(" ");
                }
            }
            printf("\n");
        }
        printf("Player: %c\n", 219);
        if (playerx < 9 && maze[playerx + 1][playery] == 0) {
            playerx++;
        }
        if (playerx > 0 && maze[playerx - 1][playery] == 0) {
            playerx--;
        }
        if (playery < 9 && maze[playerx][playery + 1] == 0) {
            playery++;
        }
        if (playery > 0 && maze[playerx][playery - 1] == 0) {
            playery--;
        }
        if (maze[playerx][playery] == 1) {
            gameover = 1;
        } else {
            score++;
        }
    }

    return 0;
}