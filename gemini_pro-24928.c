//GEMINI-pro DATASET v1.0 Category: Traffic Flow Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define WIDTH 80  // Map width
#define HEIGHT 50 // Map height

#define MAX_CARTS 100  // Maximum number of carts
#define MAX_SPEED 10   // Maximum cart speed

#define CART_SYMBOL '^' // Cart symbol

typedef struct {
    int x;     // X position
    int y;     // Y position
    int speed; // Speed
    int dir;   // Direction (0: up, 1: down, 2: left, 3: right)
} Cart;

Cart carts[MAX_CARTS]; // Array of carts
int num_carts = 0;      // Number of carts

char map[HEIGHT][WIDTH]; // Map

void init_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            map[i][j] = ' ';
        }
    }
}

void generate_carts() {
    num_carts = rand() % MAX_CARTS + 1;

    for (int i = 0; i < num_carts; i++) {
        carts[i].x = rand() % WIDTH;
        carts[i].y = rand() % HEIGHT;
        carts[i].speed = rand() % MAX_SPEED + 1;
        carts[i].dir = rand() % 4;
    }
}

void update_map() {
    init_map();

    for (int i = 0; i < num_carts; i++) {
        map[carts[i].y][carts[i].x] = CART_SYMBOL;
    }
}

void move_carts() {
    for (int i = 0; i < num_carts; i++) {
        switch (carts[i].dir) {
            case 0: // Up
                carts[i].y -= carts[i].speed;
                if (carts[i].y < 0) {
                    carts[i].y = HEIGHT - 1;
                }
                break;
            case 1: // Down
                carts[i].y += carts[i].speed;
                if (carts[i].y >= HEIGHT) {
                    carts[i].y = 0;
                }
                break;
            case 2: // Left
                carts[i].x -= carts[i].speed;
                if (carts[i].x < 0) {
                    carts[i].x = WIDTH - 1;
                }
                break;
            case 3: // Right
                carts[i].x += carts[i].speed;
                if (carts[i].x >= WIDTH) {
                    carts[i].x = 0;
                }
                break;
        }
    }
}

void print_map() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    generate_carts();

    while (1) {
        update_map();
        move_carts();
        print_map();

        sleep(1);
    }

    return 0;
}