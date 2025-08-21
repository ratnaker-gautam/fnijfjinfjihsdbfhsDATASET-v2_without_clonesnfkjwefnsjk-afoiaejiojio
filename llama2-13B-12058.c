//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x;
    int y;
} position_t;

position_t player = {10, 5};
position_t goal = {WIDTH/2, HEIGHT/2};

int main() {
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    printf("Welcome to Irregular Adventure!\n");

    while (1) {
        // Get input from user
        printf("You are at position (%d, %d). What do you do? (type 'n' to move north, 's' to move south, 'e' to move east, 'w' to move west, or 'q' to quit)\n", player.x, player.y);
        char input = getchar();

        // Handle input
        if (input == 'n') {
            player.y--;
        } else if (input == 's') {
            player.y++;
        } else if (input == 'e') {
            player.x++;
        } else if (input == 'w') {
            player.x--;
        } else if (input == 'q') {
            break;
        }

        // Print updated position
        printf("You are now at position (%d, %d).\n", player.x, player.y);

        // Check if goal reached
        if (player.x == goal.x && player.y == goal.y) {
            printf("Congratulations! You reached the goal!\n");
            break;
        }

        // Check for boundary collision
        if (player.x < 0 || player.x >= WIDTH || player.y < 0 || player.y >= HEIGHT) {
            printf("Oops! You went out of bounds!\n");
            break;
        }
    }

    return 0;
}