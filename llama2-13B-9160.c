//LLAMA2-13B DATASET v1.0 Category: Game ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10

int main() {
    srand(time(NULL));

    // Create a random word
    char word[MAX_LENGTH];
    for (int i = 0; i < MAX_LENGTH; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    // Print the word in a creative way
    for (int i = 0; i < MAX_LENGTH; i++) {
        if (i % 2 == 0) {
            printf(" %c", word[i]);
        } else {
            printf(" %c%c", word[i], word[i - 1]);
        }
    }

    // Ask the user for input
    printf("Enter a number (1-%d): ", MAX_LENGTH);
    int input;
    scanf("%d", &input);

    // Check if the input is valid
    if (input < 1 || input > MAX_LENGTH) {
        printf("Invalid input. Please try again.\n");
        return 1;
    }

    // Remove the last character of the word
    word[input - 1] = '\0';

    // Print the modified word
    for (int i = 0; i < input; i++) {
        printf("%c", word[i]);
    }

    // Print a message based on the length of the word
    if (input >= MIN_LENGTH && input <= MAX_LENGTH) {
        printf("Well done! You found a word of length %d.\n", input);
    } else {
        printf("Too short or too long. Try again!\n");
    }

    return 0;
}