//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

void display_word_list(char words[][MAX_WORD_LENGTH], int n) {
    printf("Type the following words:\n");
    for (int i = 0; i < n; i++) {
        printf("%s ", words[i]);
    }
    printf("\n\n");
}

int calculate_wpm(int word_count, double time_taken) {
    return (int)((word_count / time_taken) * 60);
}

void get_user_input(char *input, int length) {
    printf("Start typing:\n");
    fgets(input, length, stdin);
}

int main() {
    char words[MAX_WORDS][MAX_WORD_LENGTH] = {
        "hello", "world", "typing", "speed", "test",
        "program", "linux", "development", "system", "kernel",
        "repository", "function", "pointer", "variable", "structure",
        "array", "algorithm", "debugging", "efficiency", "performance",
        "optimization", "concurrency", "threading", "synchronization", "shell",
        "command", "execution", "compilation", "error", "warning", "feedback"
    };

    int word_count = 20;
    char user_input[256] = {0};
    char buffer[256] = {0};

    // Use only the first 'word_count' words from the list
    char words_to_type[MAX_WORDS][MAX_WORD_LENGTH];
    for (int i = 0; i < word_count; i++) {
        strcpy(words_to_type[i], words[i]);
    }

    srand(time(NULL));
    display_word_list(words_to_type, word_count);

    // Start timing
    clock_t start_time = clock();
    get_user_input(user_input, sizeof(user_input));
    clock_t end_time = clock();
    
    // Time taken in seconds
    double time_taken = (double)(end_time - start_time) / CLOCKS_PER_SEC;

    int typed_word_count = 0;
    char *token = strtok(user_input, " \n");
    while (token != NULL) {
        strcpy(buffer, token);
        if (strcmp(buffer, words_to_type[typed_word_count]) == 0) {
            typed_word_count++;
        }
        token = strtok(NULL, " \n");
    }

    int wpm = calculate_wpm(typed_word_count, time_taken);
    
    printf("You typed %d out of %d words correctly.\n", typed_word_count, word_count);
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Your typing speed: %d WPM\n", wpm);

    return 0;
}