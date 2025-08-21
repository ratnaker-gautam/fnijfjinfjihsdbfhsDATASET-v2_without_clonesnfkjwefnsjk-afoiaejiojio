//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 5
#define BALL_POS 0
#define PADDLE_POS 0

// Define the map
int map[MAP_SIZE][MAP_SIZE] = {{1, 1, 1, 1, 1},
                              {1, 0, 0, 0, 1},
                              {1, 0, 0, 0, 1},
                              {1, 0, 0, 0, 1},
                              {1, 1, 1, 1, 1}};

// Define the ball position
int ball_x = BALL_POS;
int ball_y = BALL_POS;

// Define the paddle position
int paddle_x = PADDLE_POS;
int paddle_y = MAP_SIZE - 1;

// Function to move the ball
void move_ball() {
    int dx = rand() % 2 - 1;
    int dy = rand() % 2 - 1;
    ball_x += dx;
    ball_y += dy;
}

// Function to move the paddle
void move_paddle() {
    int key = getchar();
    switch (key) {
        case 'w':
            paddle_y--;
            break;
        case 's':
            paddle_y++;
            break;
    }
}

int main() {
    // Game loop
    while (1) {
        // Draw the map
        for (int y = 0; y < MAP_SIZE; y++) {
            for (int x = 0; x < MAP_SIZE; x++) {
                if (map[y][x] == 1) {
                    printf("%c", '#');
                } else if (x == ball_x && y == ball_y) {
                    printf("%c", '*');
                } else if (x == paddle_x && y == paddle_y) {
                    printf("%c", '=');
                } else {
                    printf("%c", '.');
                }
            }
            printf("\n");
        }

        // Move the ball
        move_ball();

        // Move the paddle
        move_paddle();

        // Check if the ball has hit a wall
        if (ball_x < 0 || ball_x >= MAP_SIZE - 1) {
            ball_x = BALL_POS;
            ball_y--;
        }
        if (ball_y < 0) {
            ball_x = BALL_POS;
            ball_y = BALL_POS;
        }

        // Check if the ball has hit the paddle
        if (ball_x == paddle_x && ball_y == paddle_y) {
            ball_x = BALL_POS;
            ball_y--;
        }

        // Pause
        sleep(1);
    }

    return 0;
}