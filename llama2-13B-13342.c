//LLAMA2-13B DATASET v1.0 Category: Game ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    int x;
    int y;
    int direction;
} position_t;

position_t player = {100, 100, 0};

void move_player(int dir) {
    switch (dir) {
        case 1:
            player.x++;
            break;
        case 2:
            player.x++;
            player.y++;
            break;
        case 3:
            player.x--;
            player.y++;
            break;
        case 4:
            player.x--;
            break;
    }
}

void draw_player() {
    printf("\033[32m%c\033[0m", 'O');
}

void draw_forest() {
    for (int i = 0; i < 100; i++) {
        for (int j = 0; j < 100; j++) {
            if (i == 50 && j == 50) {
                printf("\033[31m%c\033[0m", 'X');
            } else {
                printf("\033[30m%c\033[0m", ' ');
            }
        }
    }
}

void main() {
    srand(time(NULL));

    printf("\033[30mWelcome to the Magical Forest\033[0m\n");

    while (1) {
        printf("\033[36mYou are at (%d, %d)\033[0m\n", player.x, player.y);

        int dir = rand() % 4;
        move_player(dir);

        draw_player();
        draw_forest();

        switch (dir) {
            case 1:
                printf("\033[31mYou move forward!\033[0m\n");
                break;
            case 2:
                printf("\033[32mYou move up and forward!\033[0m\n");
                break;
            case 3:
                printf("\033[33mYou move down and forward!\033[0m\n");
                break;
            case 4:
                printf("\033[34mYou move backward!\033[0m\n");
                break;
        }

        getchar();
    }
}