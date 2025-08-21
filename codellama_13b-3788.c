//Code Llama-13B DATASET v1.0 Category: Typing Speed Test ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LENGTH 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void print_word(Word word) {
    printf("%s", word.word);
    fflush(stdout);
}

void print_result(Word word, double time_taken) {
    printf("Word: %s\n", word.word);
    printf("Time Taken: %.2f seconds\n", time_taken);
}

int main() {
    Word words[MAX_LENGTH];
    int i, j;
    char input[MAX_WORD_LENGTH];
    clock_t start, end;
    double time_taken;

    // Generate random words
    for (i = 0; i < MAX_LENGTH; i++) {
        for (j = 0; j < MAX_WORD_LENGTH; j++) {
            words[i].word[j] = (char)('a' + rand() % 26);
        }
        words[i].word[MAX_WORD_LENGTH - 1] = '\0';
    }

    // Print the words
    for (i = 0; i < MAX_LENGTH; i++) {
        print_word(words[i]);
    }

    // Measure the time taken to print the words
    start = clock();
    for (i = 0; i < MAX_LENGTH; i++) {
        print_word(words[i]);
    }
    end = clock();
    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    // Print the result
    print_result(words[MAX_LENGTH - 1], time_taken);

    return 0;
}