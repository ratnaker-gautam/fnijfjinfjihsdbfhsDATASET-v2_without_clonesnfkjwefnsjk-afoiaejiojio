//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

int main() {
    // Initialize the screen
    printf("Welcome to my magical forest!\n");
    printf("---------------------------------\n");
    printf("|                                   |\n");
    printf("|  __  __  __  __  __  __  __  __  |)\n");
    printf("| / _ \\/ _ \\/ _ \\/ _ \\/ _ \\/ _ \\/ _ |");
    printf("| | ( o.o )|   |   |   |   |   |   |   |");
    printf("| |  __  |   |   |   |   |   |   |   |");
    printf("| | / _ \\|   |   |   |   |   |   |   |");
    printf("| |/ ___\\|   |   |   |   |   |   |   |");
    printf("|  __/\\___|   |   |   |   |   |   |   |");
    printf("|/_________/   |   |   |   |   |   |   |");
    printf("\n");

    // Generate a random forest
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            int random = rand() % 2;
            if (random == 0) {
                printf("|   ");
            } else {
                printf("|__/");
            }
        }
        printf("\n");
    }

    // Print the forest
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", (i % 2 == 0) ? ' ' : '*');
        }
        printf("\n");
    }

    // Add some magic to the forest
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 100 < 50) {
                printf("| 🧝‍♀️");
            } else {
                printf("| 🔥");
            }
        }
        printf("\n");
    }

    return 0;
}