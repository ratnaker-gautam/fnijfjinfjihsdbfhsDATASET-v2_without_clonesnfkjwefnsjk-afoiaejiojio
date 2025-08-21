//Falcon-180B DATASET v1.0 Category: Fibonacci Sequence Visualizer ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 25
#define MAX_NUMBERS 1000

int main() {
    int numbers[MAX_NUMBERS];
    int count = 0;
    int x, y;
    int choice;
    int quit = 0;

    // Initialize the first two numbers of the sequence
    numbers[0] = 0;
    numbers[1] = 1;

    // Generate random numbers for the rest of the sequence
    srand(time(NULL));
    for (int i = 2; i < MAX_NUMBERS; i++) {
        numbers[i] = rand() % 100;
    }

    // Print the initial screen
    system("clear");
    printf("FIBONACCI SEQUENCE VISUALIZER\n\n");
    for (y = 0; y < HEIGHT; y++) {
        for (x = 0; x < WIDTH; x++) {
            printf(" ");
        }
        printf("\n");
    }

    // Main loop
    while (!quit) {
        // Clear the screen
        system("clear");

        // Print the sequence
        printf("FIBONACCI SEQUENCE:\n");
        for (int i = 0; i < count; i++) {
            printf("%d ", numbers[i]);
        }
        printf("\n\n");

        // Print the visualization
        for (y = 0; y < HEIGHT; y++) {
            for (x = 0; x < WIDTH; x++) {
                if (x == 0 || y == 0 || x == WIDTH - 1 || y == HEIGHT - 1) {
                    printf("#");
                } else if (numbers[count - 1] == 0) {
                    printf(" ");
                } else {
                    printf("*");
                }
            }
            printf("\n");
        }

        // Get user input
        printf("\nPress 1 to generate a new sequence, or any other key to quit.\n");
        scanf("%d", &choice);

        // Quit the program
        if (choice!= 1) {
            quit = 1;
        } else {
            // Generate a new sequence
            count = 0;
            while (count < MAX_NUMBERS) {
                int number = rand() % 100;
                if (number!= numbers[count]) {
                    numbers[count] = number;
                    count++;
                }
            }
        }
    }

    return 0;
}