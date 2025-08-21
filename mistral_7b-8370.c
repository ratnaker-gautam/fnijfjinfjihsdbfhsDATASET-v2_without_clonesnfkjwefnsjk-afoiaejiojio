//MISTRAL-7B DATASET v1.0 Category: Typing Speed Test ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define WORD_LENGTH 10
#define NUM_WORDS 100
#define BUFFER_SIZE 256

typedef struct {
    char word[WORD_LENGTH];
    int index;
} Word;

void generate_random_words(Word words[]) {
    for (int i = 0; i < NUM_WORDS; i++) {
        for (int j = 0; j < WORD_LENGTH; j++) {
            words[i].word[j] = rand() % 26 + 'a';
        }
        words[i].index = i;
    }
}

int compare_words(const void *a, const void *b) {
    return strcmp(((Word *) a)->word, ((Word *) b)->word);
}

void print_word(const Word *word) {
    for (int i = 0; i < strlen(word->word); i++) {
        printf("%c", word->word[i]);
        fflush(stdout);
        usleep(50000);
    }
    printf(" ");
}

void print_words(Word words[]) {
    qsort(words, NUM_WORDS, sizeof(Word), compare_words);
    for (int i = 0; i < NUM_WORDS; i++) {
        print_word(&words[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Word words[NUM_WORDS];

    generate_random_words(words);

    clock_t start = clock();
    print_words(words);
    clock_t end = clock();

    double typing_speed = (double) (NUM_WORDS * WORD_LENGTH) / ((end - start) / CLOCKS_PER_SEC);
    printf("Typing speed: %.2f words per minute\n", typing_speed);

    return 0;
}