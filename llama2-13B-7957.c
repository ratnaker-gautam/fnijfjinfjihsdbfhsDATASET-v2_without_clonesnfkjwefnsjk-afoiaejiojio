//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 50
#define MAGIC_NUMBER 42

int main() {
    srand(time(NULL));

    // Generate a random poem
    char poem[MAX_LEN];
    for (int i = 0; i < MAX_LEN; i++) {
        poem[i] = 'a' + (rand() % 26);
    }

    // Print the poem
    printf("A random poem:\n%s\n", poem);

    // Generate a random word
    char word[MAX_LEN];
    for (int i = 0; i < MAX_LEN; i++) {
        word[i] = 'a' + (rand() % 26);
    }

    // Check if the word is a palindrome
    int is_palindrome = 1;
    for (int i = 0; i < MAX_LEN / 2; i++) {
        if (word[i] != word[MAX_LEN - i - 1]) {
            is_palindrome = 0;
            break;
        }
    }

    // Print the result
    if (is_palindrome) {
        printf("The word is a palindrome!\n");
    } else {
        printf("The word is not a palindrome.\n");
    }

    // Generate a random number between 1 and 10
    int number = (rand() % 10) + 1;

    // Print the result
    printf("A random number between 1 and 10 is: %d\n", number);

    // Generate a random integer between -100 and 100
    int integer = (rand() % 200) - 100;

    // Print the result
    printf("A random integer between -100 and 100 is: %d\n", integer);

    return 0;
}