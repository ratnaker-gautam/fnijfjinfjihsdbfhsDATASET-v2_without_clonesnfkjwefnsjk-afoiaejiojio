//LLAMA2-13B DATASET v1.0 Category: Game ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define LETTERS 26

// Define a struct to represent a "word"
struct word {
    char letter[LETTERS];
    int length;
};

// Function to generate a random word
struct word generate_word() {
    int i, j, length;
    char letter[LETTERS];

    // Generate a random length for the word
    length = rand() % 5 + 1;

    // Initialize the word with random letters
    for (i = 0; i < length; i++) {
        letter[i] = 'A' + (rand() % LETTERS);
    }

    return (struct word) { letter, length };
}

// Function to print the word in a creative way
void print_word(struct word word) {
    int i;

    // Print the word in a zig-zag pattern
    for (i = 0; i < word.length; i++) {
        printf("%c", word.letter[i]);
        if (i % 2 == 0) {
            printf(" ");
        }
    }
}

int main() {
    struct word word;

    // Generate a random word and print it
    word = generate_word();
    print_word(word);

    return 0;
}