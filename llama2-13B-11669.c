//LLAMA2-13B DATASET v1.0 Category: Table Game ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define WIDTH 80
#define HEIGHT 25
#define TREASURES 5
#define TIME 1000

struct treasure {
    char name[20];
    int x;
    int y;
};

int main() {
    srand(time(NULL));
    struct treasure treasures[TREASURES] = {
        {"Gold Coin", 5, 5},
        {"Magic Crystal", 15, 10},
        {"Rare Book", 20, 15},
        {"Gemstone", 25, 20},
        {"Mystery Item", 30, 25}
    };

    char prompt[WIDTH];
    int row, col;
    int remainingTime = TIME;

    // Initialize the game board
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || j == 0 || i == HEIGHT - 1 || j == WIDTH - 1) {
                prompt[j] = ' ';
            } else {
                prompt[j] = '#';
            }
        }
    }

    // Print the game board
    printf("Welcome to the Invasive Treasure Hunt!\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", prompt[j]);
        }
        printf("\n");
    }

    // Start the game loop
    while (remainingTime > 0) {
        // Get the player's move
        printf("You have %d seconds left. Where would you like to move? (type 'up', 'down', 'left', or 'right')\n", remainingTime);
        char direction;
        scanf(" %c", &direction);

        // Handle player's move
        if (direction == 'up') {
            row = (rand() % HEIGHT) + 1;
            col = (rand() % WIDTH) + 1;
            if (prompt[col - 1] == ' ') {
                prompt[col - 1] = treasures[rand() % TREASURES].name;
                treasures[rand() % TREASURES].x = col;
                treasures[rand() % TREASURES].y = row;
                remainingTime -= 10;
            }
        } else if (direction == 'down') {
            row = (rand() % HEIGHT) - 1;
            col = (rand() % WIDTH) + 1;
            if (prompt[col - 1] == ' ') {
                prompt[col - 1] = treasures[rand() % TREASURES].name;
                treasures[rand() % TREASURES].x = col;
                treasures[rand() % TREASURES].y = row;
                remainingTime -= 10;
            }
        } else if (direction == 'left') {
            row = (rand() % HEIGHT) + 1;
            col = (rand() % WIDTH) - 1;
            if (prompt[col] == ' ') {
                prompt[col] = treasures[rand() % TREASURES].name;
                treasures[rand() % TREASURES].x = col;
                treasures[rand() % TREASURES].y = row;
                remainingTime -= 10;
            }
        } else if (direction == 'right') {
            row = (rand() % HEIGHT) + 1;
            col = (rand() % WIDTH) + 1;
            if (prompt[col] == ' ') {
                prompt[col] = treasures[rand() % TREASURES].name;
                treasures[rand() % TREASURES].x = col;
                treasures[rand() % TREASURES].y = row;
                remainingTime -= 10;
            }
        }

        // Print the updated game board
        for (int i = 0; i < HEIGHT; i++) {
            for (int j = 0; j < WIDTH; j++) {
                printf("%c", prompt[j]);
            }
            printf("\n");
        }
    }

    // Print the final score
    printf("You found %d treasures in %d seconds!\n", treasures[0].x, remainingTime);

    return 0;
}