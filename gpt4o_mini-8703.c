//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20
#define TEST_TIME 30 // in seconds
#define BUFFER_SIZE 256

void generate_random_words(char words[MAX_WORDS][MAX_WORD_LENGTH]) {
    const char *sample_words[] = {
        "adventure", "whimsical", "ethereal", "serendipity", "ephemeral",
        "quintessential", "paradigm", "luminescence", "abundance", "jubilee",
        "paradox", "harmony", "conundrum", "dauntless", "effervescence",
        "kaleidoscope", "resilience", "sonder", "petrichor", "wilderness"
    };

    int sample_size = sizeof(sample_words) / sizeof(sample_words[0]);
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(words[i], sample_words[rand() % sample_size]);
    }
}

void display_words(char words[MAX_WORDS][MAX_WORD_LENGTH], int num_words) {
    printf("\nType the following words as fast as you can:\n\n");
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n\n");
}

int typing_test() {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    generate_random_words(words);

    time_t start_time = time(NULL);
    int words_typed = 0;
    char user_input[BUFFER_SIZE];

    display_words(words, MAX_WORDS);

    printf("You have %d seconds to type. Get ready...\n", TEST_TIME);
    sleep(3); // Pause before starting test

    while (1) {
        printf("Type here: ");
        fgets(user_input, BUFFER_SIZE, stdin);
        
        // Remove trailing newline
        size_t length = strlen(user_input);
        if (length > 0 && user_input[length - 1] == '\n') {
            user_input[length - 1] = '\0';
        }

        time_t current_time = time(NULL);
        if (difftime(current_time, start_time) >= TEST_TIME) {
            break; // End test after specified time
        }

        // Compare user input with the generated words
        if (strcmp(user_input, words[words_typed]) == 0) {
            words_typed++;
            printf("Correct! Typed %d words.\n", words_typed);
        } else {
            printf("Incorrect! The correct word was: %s\n", words[words_typed]);
        }

        if (words_typed >= MAX_WORDS) {
            break; // Finished typing all words
        }
    }

    printf("\nTest completed! You typed %d words in %d seconds.\n", words_typed, TEST_TIME);
    return words_typed;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    printf("Welcome to the Typing Speed Test!\n");
    printf("Test your typing speed and accuracy in 30 seconds.\n");

    typing_test();

    printf("Thank you for participating! Keep practicing to improve your speed and accuracy.\n");
    return 0;
}