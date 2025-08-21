//LLAMA2-13B DATASET v1.0 Category: Game ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

// Define some constants and variables
#define MAX_STRING_LENGTH 50
#define NUM_STARS 10
#define STAR_SIZE 5

// Function to generate a random string
void generateRandomString(char *str) {
    srand(time(NULL));
    for (int i = 0; i < MAX_STRING_LENGTH; i++) {
        str[i] = 'a' + (rand() % 26);
    }
}

// Function to draw stars
void drawStars(int x, int y, int size) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            if (i == j) {
                printf(" ");
            } else {
                printf("-");
            }
        }
        printf("\n");
    }
}

int main() {
    // Create a random string
    char str[MAX_STRING_LENGTH];
    generateRandomString(str);

    // Print the string in a starry background
    int x = 0;
    int y = 0;
    int size = 5;
    drawStars(x, y, size);
    printf(" %s\n", str);

    // Create a starry background
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            if (i == j) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    return 0;
}