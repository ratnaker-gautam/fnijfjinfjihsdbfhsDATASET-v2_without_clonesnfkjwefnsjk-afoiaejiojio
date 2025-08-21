//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_WORD_LEN 30
#define WPM_THRESHOLD 50

typedef struct {
    char word[MAX_WORD_LEN + 1];
    int length;
    int correct;
} Word;

void init_words(Word words[MAX_WORDS]) {
    int i;
    for (i = 0; i < MAX_WORDS; i++) {
        words[i].length = rand() % MAX_WORD_LEN + 1;
        words[i].word[words[i].length] = '\0';
        words[i].correct = 0;
    }
}

int main() {
    int i, j, correct = 0, total = 0, wpm = 0;
    Word words[MAX_WORDS];
    init_words(words);
    printf("C Typing Speed Test\n");
    printf("=====================\n");
    printf("Press enter to start...\n");
    getchar();
    struct timespec start, end;
    clock_gettime(CLOCK_MONOTONIC, &start);
    for (i = 0; i < 10; i++) {
        for (j = 0; j < MAX_WORDS; j++) {
            printf("%s ", words[j].word);
            if (words[j].length > 0) {
                total++;
            }
        }
        printf("\n");
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double time_taken = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) * 1e-9;
    wpm = (double)total / time_taken * 60;
    printf("\nTest complete.\n");
    printf("Words per minute: %.2f\n", wpm);
    printf("Correct words: %d\n", correct);
    printf("Incorrect words: %d\n", total - correct);
    return 0;
}