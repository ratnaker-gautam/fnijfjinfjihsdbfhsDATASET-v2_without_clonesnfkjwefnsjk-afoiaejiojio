//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 10
#define MAX_WORD_LENGTH 20
#define MAX_INPUT_LENGTH 100

void generate_random_words(char words[][MAX_WORD_LENGTH], int num_words) {
    const char *word_bank[MAX_WORDS] = {
        "programming", "language", "function", "variable", "compiler",
        "syntax", "debugging", "algorithm", "execution", "development"
    };

    srand(time(NULL));
    for(int i = 0; i < num_words; i++) {
        strcpy(words[i], word_bank[rand() % MAX_WORDS]);
    }
}

void display_words(char words[][MAX_WORD_LENGTH], int num_words) {
    printf("Type the following words as fast as you can:\n");
    for(int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int check_input(char *input, char words[][MAX_WORD_LENGTH], int num_words) {
    char *token = strtok(input, " ");
    int i = 0;

    while (token != NULL && i < num_words) {
        if (strcmp(token, words[i]) != 0) {
            return 0; // Mismatch found
        }
        token = strtok(NULL, " ");
        i++;
    }
    return i == num_words; // Return 1 if all words matched, 0 otherwise
}

void start_typing_test() {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    char user_input[MAX_INPUT_LENGTH];
    clock_t start_time, end_time;
    double time_taken;

    // Generate random words
    generate_random_words(words, MAX_WORDS);
    display_words(words, MAX_WORDS);

    printf("Press ENTER to start...\n");
    getchar(); // Wait for user to press ENTER

    start_time = clock();
    printf("Start typing now:\n");

    // Get user input
    fgets(user_input, MAX_INPUT_LENGTH, stdin);

    // End time
    end_time = clock();

    // Calculate time taken
    time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;

    // Remove newline character from input
    user_input[strcspn(user_input, "\n")] = 0;

    // Check user input
    if (check_input(user_input, words, MAX_WORDS)) {
        printf("Well done! You typed correctly.\n");
    } else {
        printf("Some words were incorrect. Try again!\n");
    }

    printf("Time taken: %.2f seconds\n", time_taken);
}

int main() {
    char again = 'y';
    
    while (again == 'y' || again == 'Y') {
        start_typing_test();
        printf("Do you want to try again? (y/n): ");
        scanf(" %c", &again);
        getchar(); // Clear the newline character left in the buffer
    }

    printf("Thank you for participating in the typing speed test!\n");
    return 0;
}