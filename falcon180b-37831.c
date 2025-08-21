//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 50
#define WORD_LENGTH 10

int main() {
    char words[MAX_WORDS][WORD_LENGTH];
    int num_words;
    int correct_words = 0;
    int wrong_words = 0;
    int total_words = 0;
    int i, j;
    int score = 0;
    int speed = 0;
    int start_time, end_time;

    // Initialize random seed
    srand(time(NULL));

    // Fill words array with random words
    for (i = 0; i < MAX_WORDS; i++) {
        for (j = 0; j < WORD_LENGTH; j++) {
            words[i][j] = rand() % 26 + 'a';
        }
        words[i][WORD_LENGTH - 1] = '\0';
    }

    // Prompt user for number of words to type
    printf("How many words would you like to type? (1-50) ");
    scanf("%d", &num_words);

    // Start timer
    start_time = clock();

    // Display words for user to type
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    // Get user input
    for (i = 0; i < num_words; i++) {
        fgets(words[i], WORD_LENGTH, stdin);
        if (strcmp(words[i], words[i - 1]) == 0) {
            correct_words++;
        } else {
            wrong_words++;
        }
        total_words++;
    }

    // Stop timer
    end_time = clock();

    // Calculate score
    score = (correct_words * 100) / total_words;

    // Calculate speed
    speed = (total_words / (end_time - start_time)) * 60;

    // Display results
    printf("\nYou typed %d words correctly out of %d.\n", correct_words, total_words);
    printf("Your score is %d%% and your speed is %d words per minute.\n", score, speed);

    return 0;
}