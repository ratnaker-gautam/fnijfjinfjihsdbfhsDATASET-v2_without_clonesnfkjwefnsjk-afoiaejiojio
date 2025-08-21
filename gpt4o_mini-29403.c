//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define WORD_COUNT 10
#define MAX_WORD_LENGTH 20

char *word_list[WORD_COUNT] = {
    "abundant", "bittersweet", "courageous", 
    "delightful", "enthusiasm", "fascinating", 
    "gregarious", "harmonious", "inspirational", 
    "jubilant"
};

void shuffle_words(char **words, int count) {
    srand(time(NULL));
    for (int i = 0; i < count - 1; i++) {
        int j = i + rand() / (RAND_MAX / (count - i) + 1);
        char *temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }
}

void display_words(char **words, int count) {
    printf("Type the following words as fast as you can:\n");
    for (int i = 0; i < count; i++) {
        printf("%s  ", words[i]);
    }
    printf("\n\n");
}

int main() {
    char input[WORD_COUNT * MAX_WORD_LENGTH];
    clock_t start_time, end_time;

    shuffle_words(word_list, WORD_COUNT);
    display_words(word_list, WORD_COUNT);

    printf("Press ENTER when you are ready to type...\n");
    getchar();

    start_time = clock();

    printf("Start typing:\n");
    fgets(input, sizeof(input), stdin);

    end_time = clock();

    // Remove trailing newline character from the input
    size_t length = strlen(input);
    if (length > 0 && input[length - 1] == '\n') {
        input[length - 1] = '\0';
    }

    // Calculate time taken
    double time_taken = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;

    // Calculate the number of correct words typed
    int correct_count = 0;
    char *token = strtok(input, " ");
    while (token != NULL) {
        for (int i = 0; i < WORD_COUNT; i++) {
            if (strcmp(token, word_list[i]) == 0) {
                correct_count++;
                break;
            }
        }
        token = strtok(NULL, " ");
    }

    int total_words = WORD_COUNT;
    double words_per_minute = (correct_count / time_taken) * 60;

    // Display results
    printf("\n--- Results ---\n");
    printf("Total Words: %d\n", total_words);
    printf("Correct Words: %d\n", correct_count);
    printf("Time Taken: %.2f seconds\n", time_taken);
    printf("Words Per Minute: %.2f\n", words_per_minute);

    return 0;
}