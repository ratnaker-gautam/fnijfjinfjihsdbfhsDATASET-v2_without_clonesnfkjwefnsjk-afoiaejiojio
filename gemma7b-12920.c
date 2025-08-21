//Gemma-7B DATASET v1.0 Category: Typing Speed Test ; Style: expert-level
#include <stdio.h>
#include <time.h>

#define MAX_WORDS 100

typedef struct Word {
    char word[MAX_WORDS];
    int time;
} Word;

Word words[MAX_WORDS];

void generate_words() {
    for (int i = 0; i < MAX_WORDS; i++) {
        words[i].word[0] = 'a' + i;
        words[i].time = rand() % 500;
    }
}

int main() {
    generate_words();

    clock_t start, end;
    double time_taken;

    printf("Enter the number of words you want to type: ");
    int num_words = 0;
    scanf("%d", &num_words);

    start = clock();

    for (int i = 0; i < num_words; i++) {
        printf("Enter the word: ");
        char word[MAX_WORDS];
        scanf("%s", word);

        for (int j = 0; j < MAX_WORDS; j++) {
            if (strcmp(word, words[j].word) == 0) {
                words[j].time = clock() - start;
                break;
            }
        }
    }

    end = clock();

    time_taken = (double)(end - start) / CLOCKS_PER_SEC;

    printf("Your typing speed is: %.2f words per second", (double)num_words / time_taken);

    return 0;
}