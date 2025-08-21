//GPT-4o-mini DATASET v1.0 Category: Game ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 15

// Function prototypes
void display_instructions();
void play_game();
int check_guess(const char *word, const char *guess);
void display_results(int correct, int total);
void clear_input_buffer();

// Array of words to choose from
const char *words[MAX_WORDS] = {
    "sunshine", "ocean", "mountain", "forest", "river",
    "sky", "desert", "island", "cloud", "rain"
};

int main() {
    srand(time(NULL)); // Seed random number generator
    display_instructions();
    play_game();

    return 0;
}

void display_instructions() {
    printf("Welcome to the Word Guessing Game!\n");
    printf("You will have 5 attempts to guess a word from a predefined list.\n");
    printf("Type your guess and press Enter. Good luck!\n");
}

void play_game() {
    char guess[MAX_WORD_LENGTH];
    int total_attempts = 5;
    int correct_guesses = 0;
    int random_index = rand() % MAX_WORDS;
    const char *selected_word = words[random_index];

    printf("\nThe word has %lu letters. Start guessing:\n", strlen(selected_word));

    for (int attempts = 0; attempts < total_attempts; attempts++) {
        printf("Attempt %d: ", attempts + 1);
        fgets(guess, sizeof(guess), stdin);
        
        // Remove newline character
        guess[strcspn(guess, "\n")] = 0;

        if (check_guess(selected_word, guess)) {
            printf("Congratulations! You've guessed the word: %s\n", selected_word);
            correct_guesses++;
            break;
        } else {
            printf("Incorrect guess. Try again!\n");
        }
    }

    display_results(correct_guesses, total_attempts);
}

int check_guess(const char *word, const char *guess) {
    return strcmp(word, guess) == 0;
}

void display_results(int correct, int total) {
    if (correct > 0) {
        printf("You successfully guessed the word within %d attempts!\n", total);
    } else {
        printf("You've used all attempts. Better luck next time!\n");
    }
}

void clear_input_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}