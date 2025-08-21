//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: Dennis Ritchie
/* A simple, text-based Breakout game clone in the style of Dennis Ritchie */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Constants */
#define WIDTH 80
#define HEIGHT 25
#define PADDLE_WIDTH 5
#define BALL_SIZE 1

/* Data structures */
typedef struct {
    int x, y;
} point;

typedef struct {
    point pos;
    int dx, dy;
} ball;

typedef struct {
    point pos;
} paddle;

/* Function prototypes */
void init_game(ball *ball, paddle *paddle);
void draw_game(ball *ball, paddle *paddle);
void update_game(ball *ball, paddle *paddle);
void handle_input(paddle *paddle);

/* Main function */
int main() {
    /* Initialize the game */
    srand(time(NULL));
    ball ball;
    paddle paddle;
    init_game(&ball, &paddle);

    /* Game loop */
    while (1) {
        /* Draw the game */
        draw_game(&ball, &paddle);

        /* Update the game */
        update_game(&ball, &paddle);

        /* Handle input */
        handle_input(&paddle);
    }

    return 0;
}

/* Initializes the game */
void init_game(ball *ball, paddle *paddle) {
    /* Initialize the ball */
    ball->pos.x = WIDTH / 2;
    ball->pos.y = HEIGHT / 2;
    ball->dx = rand() % 2 ? 1 : -1;
    ball->dy = rand() % 2 ? 1 : -1;

    /* Initialize the paddle */
    paddle->pos.x = WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle->pos.y = HEIGHT - 1;
}

/* Draws the game */
void draw_game(ball *ball, paddle *paddle) {
    /* Clear the screen */
    system("clear");

    /* Draw the top border */
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");

    /* Draw the rest of the game */
    for (int i = 0; i < HEIGHT; i++) {
        printf("#");
        for (int j = 0; j < WIDTH; j++) {
            if (i == ball->pos.y && j == ball->pos.x) {
                printf("o");
            } else if (i == paddle->pos.y && j >= paddle->pos.x && j < paddle->pos.x + PADDLE_WIDTH) {
                printf("=");
            } else {
                printf(" ");
            }
        }
        printf("#\n");
    }

    /* Draw the bottom border */
    for (int i = 0; i < WIDTH; i++) {
        printf("#");
    }
    printf("\n");
}

/* Updates the game */
void update_game(ball *ball, paddle *paddle) {
    /* Update the ball's position */
    ball->pos.x += ball->dx;
    ball->pos.y += ball->dy;

    /* Check if the ball has hit the left or right wall */
    if (ball->pos.x < 0 || ball->pos.x >= WIDTH) {
        ball->dx *= -1;
    }

    /* Check if the ball has hit the top or bottom wall */
    if (ball->pos.y < 0) {
        ball->dy *= -1;
    } else if (ball->pos.y >= HEIGHT) {
        /* The player has lost */
        printf("You lose!\n");
        exit(0);
    }

    /* Check if the ball has hit the paddle */
    if (ball->pos.y == paddle->pos.y && ball->pos.x >= paddle->pos.x && ball->pos.x < paddle->pos.x + PADDLE_WIDTH) {
        ball->dy *= -1;
    }
}

/* Handles input from the player */
void handle_input(paddle *paddle) {
    /* Get the player's input */
    char input = getchar();

    /* Move the paddle left or right */
    if (input == 'a' || input == 'A') {
        paddle->pos.x--;
    } else if (input == 'd' || input == 'D') {
        paddle->pos.x++;
    }

    /* Make sure the paddle doesn't move off the screen */
    if (paddle->pos.x < 0) {
        paddle->pos.x = 0;
    } else if (paddle->pos.x >= WIDTH - PADDLE_WIDTH) {
        paddle->pos.x = WIDTH - PADDLE_WIDTH - 1;
    }
}