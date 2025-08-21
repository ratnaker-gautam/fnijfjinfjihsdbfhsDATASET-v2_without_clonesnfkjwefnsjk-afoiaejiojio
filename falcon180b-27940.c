//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TIME 60
#define MAX_WORDS 50

int main() {
    // Initialize variables
    int score = 0;
    int wrong = 0;
    int time_left = MAX_TIME;
    char word[MAX_WORDS][20];
    int word_index = 0;
    int word_length;

    // Seed random number generator
    srand(time(NULL));

    // Fill word array with random words
    for (int i = 0; i < MAX_WORDS; i++) {
        word_length = rand() % 6 + 5;
        for (int j = 0; j < word_length; j++) {
            word[i][j] = rand() % 26 + 'a';
        }
        word[i][word_length] = '\0';
    }

    // Start timer
    time_t start_time = time(NULL);

    // Main loop
    while (time_left > 0 && word_index < MAX_WORDS) {
        // Print current word
        printf("Current word: %s\n", word[word_index]);

        // Read input
        char input[20];
        fgets(input, sizeof(input), stdin);

        // Remove newline character from input
        input[strcspn(input, "\n")] = '\0';

        // Check if input is correct
        if (strcmp(input, word[word_index]) == 0) {
            score++;
        } else {
            wrong++;
        }

        // Move to next word
        word_index++;

        // Decrease time left
        time_left--;
    }

    // Stop timer
    time_t end_time = time(NULL);
    double elapsed_time = difftime(end_time, start_time);

    // Print results
    printf("Your final score is %d out of %d.\n", score, MAX_WORDS);
    printf("You took %.2f seconds to complete the test.\n", elapsed_time);
    printf("You typed %d words correctly and %d words incorrectly.\n", score, wrong);

    return 0;
}