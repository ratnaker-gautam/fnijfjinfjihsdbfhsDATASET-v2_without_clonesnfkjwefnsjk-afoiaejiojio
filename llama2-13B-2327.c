//LLAMA2-13B DATASET v1.0 Category: Memory Game ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORD_LENGTH 20
#define MAX_HEARTS 10

// Define a struct to hold a word and its corresponding heart count
typedef struct {
    char word[MAX_WORD_LENGTH];
    int hearts;
} word_heart_t;

// Function to generate a random word and its corresponding heart count
void generate_word(word_heart_t *word) {
    int i, j;
    char c;

    // Generate a random word
    for (i = 0; i < MAX_WORD_LENGTH; i++) {
        c = 'a' + (rand() % 26);
        word->word[i] = c;
    }

    // Generate a random heart count
    word->hearts = rand() % MAX_HEARTS + 1;
}

// Function to print the word and its heart count
void print_word(word_heart_t *word) {
    printf("The word is: %s\n", word->word);
    printf("It has %d heart%s\n", word->hearts,
           word->hearts == 1 ? "s" : "s");
}

// Function to play the memory game
void play_game() {
    word_heart_t word;
    int guessed = 0;

    // Generate a random word and its corresponding heart count
    generate_word(&word);

    // Print the word and its heart count
    print_word(&word);

    // Loop until the player guesses the word correctly
    while (!guessed) {
        // Ask the player to guess a letter
        printf("Guess a letter: ");
        char guess = getchar();

        // Check if the letter is in the word
        for (int i = 0; i < MAX_WORD_LENGTH; i++) {
            if (word.word[i] == guess) {
                // If the letter is in the word, increment the heart count
                word.hearts++;
                break;
            }
        }

        // Print the updated word and heart count
        print_word(&word);

        // Check if the player guessed the word correctly
        if (word.hearts == MAX_HEARTS) {
            printf("Congratulations! You guessed the word correctly!\n");
            guessed = 1;
        }
    }
}

int main() {
    srand(time(NULL));

    // Play the memory game
    play_game();

    return 0;
}