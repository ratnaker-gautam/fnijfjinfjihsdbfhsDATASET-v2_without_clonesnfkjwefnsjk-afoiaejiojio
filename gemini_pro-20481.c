//GEMINI-pro DATASET v1.0 Category: Typing Speed Test ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LEN 20
#define NUM_WORDS 100

char words[NUM_WORDS][MAX_WORD_LEN];

void generate_words() {
    srand(time(NULL));
    for (int i = 0; i < NUM_WORDS; i++) {
        int len = rand() % MAX_WORD_LEN + 1;
        for (int j = 0; j < len; j++) {
            words[i][j] = (char)('a' + rand() % 26);
        }
        words[i][len] = '\0';
    }
}

void print_words() {
    for (int i = 0; i < NUM_WORDS; i++) {
        printf("%s ", words[i]);
    }
    printf("\n");
}

int main() {
    generate_words();
    print_words();

    char input[MAX_WORD_LEN];
    int correct = 0;
    int incorrect = 0;
    double start_time = time(NULL);
    for (int i = 0; i < NUM_WORDS; i++) {
        printf("Type the word: ");
        scanf("%s", input);
        if (strcmp(input, words[i]) == 0) {
            correct++;
        } else {
            incorrect++;
        }
    }
    double end_time = time(NULL);
    double time_taken = end_time - start_time;
    printf("Correct: %d\n", correct);
    printf("Incorrect: %d\n", incorrect);
    printf("Time taken: %.2f seconds\n", time_taken);
    printf("Typing speed: %.2f words per minute\n", (double)correct / time_taken * 60);

    return 0;
}