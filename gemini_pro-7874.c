//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 20

void generate_random_words(char words[][MAX_WORD_LEN], int num_words) {
    char alphabet[] = "abcdefghijklmnopqrstuvwxyz";
    for (int i = 0; i < num_words; i++) {
        int word_len = rand() % MAX_WORD_LEN + 1;
        for (int j = 0; j < word_len; j++) {
            words[i][j] = alphabet[rand() % 26];
        }
        words[i][word_len] = '\0';
    }
}

void print_words(char words[][MAX_WORD_LEN], int num_words) {
    for (int i = 0; i < num_words; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    char words[MAX_WORDS][MAX_WORD_LEN];
    int num_words = 10;
    generate_random_words(words, num_words);
    print_words(words, num_words);

    char typed_words[MAX_WORDS][MAX_WORD_LEN];
    time_t start_time = time(NULL);
    for (int i = 0; i < num_words; i++) {
        scanf("%s", typed_words[i]);
    }
    time_t end_time = time(NULL);

    int correct_words = 0;
    for (int i = 0; i < num_words; i++) {
        if (strcmp(typed_words[i], words[i]) == 0) {
            correct_words++;
        }
    }

    double time_taken = difftime(end_time, start_time);
    double wpm = (double)correct_words / time_taken * 60;

    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Correct words: %d\n", correct_words);
    printf("WPM: %.2f\n", wpm);

    return 0;
}