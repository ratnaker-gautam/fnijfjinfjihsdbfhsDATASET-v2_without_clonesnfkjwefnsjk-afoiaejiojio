//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_WORDS 100
#define WORD_LENGTH 8

// Function to generate a random word
char *generate_word() {
    char word[WORD_LENGTH];
    for (int i = 0; i < WORD_LENGTH; i++) {
        word[i] = 'a' + rand() % 26;
    }
    word[WORD_LENGTH - 1] = '\0';
    return word;
}

// Function to print the words to the console
void print_words(char *words[]) {
    for (int i = 0; i < NUM_WORDS; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

// Function to check if the user's input is correct
int check_input(char *user_input, char *correct_input) {
    int len = strlen(user_input);
    int correct_len = strlen(correct_input);

    if (len!= correct_len) {
        return 0;
    }

    for (int i = 0; i < len; i++) {
        if (user_input[i]!= correct_input[i]) {
            return 0;
        }
    }

    return 1;
}

int main() {
    srand(time(NULL));

    // Generate random words
    char *words[NUM_WORDS];
    for (int i = 0; i < NUM_WORDS; i++) {
        words[i] = generate_word();
    }

    // Print the words to the console
    printf("Welcome to the Post-Apocalyptic Typing Speed Test!\n\n");
    print_words(words);

    // Start the test
    int num_correct = 0;
    int num_incorrect = 0;
    int total_words = 0;

    printf("\nType the words as fast as you can!\n\n");

    while (total_words < NUM_WORDS) {
        char user_input[WORD_LENGTH];
        scanf("%s", user_input);

        total_words++;

        if (check_input(user_input, words[total_words - 1])) {
            num_correct++;
        } else {
            num_incorrect++;
        }
    }

    // Print the results
    printf("\nTest complete!\n");
    printf("You typed %d words correctly and %d words incorrectly.\n", num_correct, num_incorrect);

    return 0;
}