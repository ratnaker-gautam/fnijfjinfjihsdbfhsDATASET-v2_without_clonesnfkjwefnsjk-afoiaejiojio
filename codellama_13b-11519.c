//Code Llama-13B DATASET v1.0 Category: Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define WIDTH 80
#define HEIGHT 24
#define MAX_SNAKES 4

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position head;
    Position tail;
    int length;
    int direction;
    char color;
} Snake;

typedef struct {
    Position position;
    char symbol;
} Food;

Snake snakes[MAX_SNAKES];
Food food;

void init_game(void) {
    int i;

    for (i = 0; i < MAX_SNAKES; i++) {
        snakes[i].head.x = rand() % WIDTH;
        snakes[i].head.y = rand() % HEIGHT;
        snakes[i].tail.x = snakes[i].head.x;
        snakes[i].tail.y = snakes[i].head.y;
        snakes[i].length = 1;
        snakes[i].direction = rand() % 4;
        snakes[i].color = (char)('A' + i);
    }

    food.position.x = rand() % WIDTH;
    food.position.y = rand() % HEIGHT;
    food.symbol = '*';
}

void update_snakes(void) {
    int i;

    for (i = 0; i < MAX_SNAKES; i++) {
        switch (snakes[i].direction) {
            case 0: // Up
                snakes[i].head.y--;
                break;
            case 1: // Right
                snakes[i].head.x++;
                break;
            case 2: // Down
                snakes[i].head.y++;
                break;
            case 3: // Left
                snakes[i].head.x--;
                break;
        }

        if (snakes[i].head.x < 0 || snakes[i].head.x >= WIDTH || snakes[i].head.y < 0 || snakes[i].head.y >= HEIGHT) {
            printf("Snake %c crashed!\n", snakes[i].color);
            exit(1);
        }

        if (snakes[i].head.x == food.position.x && snakes[i].head.y == food.position.y) {
            printf("Snake %c ate food!\n", snakes[i].color);
            food.position.x = rand() % WIDTH;
            food.position.y = rand() % HEIGHT;
            snakes[i].length++;
        }

        snakes[i].tail.x = snakes[i].head.x;
        snakes[i].tail.y = snakes[i].head.y;
    }
}

void draw_snakes(void) {
    int i;

    for (i = 0; i < MAX_SNAKES; i++) {
        printf("\033[%d;%dH%c", snakes[i].head.y + 1, snakes[i].head.x + 1, snakes[i].color);
    }
}

void draw_food(void) {
    printf("\033[%d;%dH%c", food.position.y + 1, food.position.x + 1, food.symbol);
}

int main(void) {
    init_game();

    while (1) {
        system("clear");

        update_snakes();
        draw_snakes();
        draw_food();

        usleep(500000);
    }

    return 0;
}