//LLAMA2-13B DATASET v1.0 Category: Game ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

void print_rainbow(void);

int main(void) {
    int i, j, k;
    char str[MAX_LENGTH];
    char magic_word[MAX_LENGTH];

    srand(time(NULL));

    // Generate a random magic word
    for (i = 0; i < MAX_LENGTH; i++) {
        magic_word[i] = rand() % 26 + 'a';
    }

    // Print the magic word in a rainbow
    print_rainbow();

    // Read a line from the user
    fgets(str, MAX_LENGTH, stdin);

    // Check if the user's input is the magic word
    for (i = 0; i < MAX_LENGTH; i++) {
        if (str[i] != magic_word[i]) {
            break;
        }
    }

    if (i == MAX_LENGTH) {
        printf("Congratulations! You guessed the magic word!\n");
    } else {
        printf("Better luck next time...\n");
    }

    return 0;
}

void print_rainbow(void) {
    int i;
    for (i = 0; i < MAX_LENGTH; i++) {
        printf("%c%s", (i % 26) + 'a', (i % 26) + 'a' == 0 ? "\n" : "");
    }
}