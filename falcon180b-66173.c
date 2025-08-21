//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

int main() {
    char words[MAX_WORDS][MAX_WORD_LENGTH];
    int num_words;
    int i, j, score = 0;
    double time_elapsed;

    srand(time(NULL));

    // Fill words array with random words
    for (i = 0; i < MAX_WORDS; i++) {
        words[i][0] = 'a' + rand() % 26;
        for (j = 1; j < MAX_WORD_LENGTH && words[i][j - 1]!= '\0'; j++) {
            words[i][j] = 'a' + rand() % 26;
        }
        words[i][j] = '\0';
    }

    // Get number of words from user
    printf("Enter the number of words to type (1 to %d): ", MAX_WORDS);
    scanf("%d", &num_words);

    // Start timer
    clock_t start_time = clock();

    // Display words for user to type
    for (i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");

    // Get user input
    char input[MAX_WORD_LENGTH * num_words + 1];
    scanf("%s", input);

    // Stop timer
    clock_t end_time = clock();
    time_elapsed = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    // Check if input matches words
    for (i = 0; i < num_words; i++) {
        if (strcmp(words[i], input)!= 0) {
            printf("Incorrect word at position %d\n", i + 1);
            break;
        }
    }

    // Calculate WPM
    if (time_elapsed > 0) {
        score = (int)(60 / time_elapsed);
    }

    printf("Your typing speed is %d words per minute\n", score);

    return 0;
}