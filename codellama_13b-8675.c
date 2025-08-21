//Code Llama-13B DATASET v1.0 Category: Typing Speed Test ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 20
#define MAX_WORD_COUNT 100

typedef struct {
    char word[MAX_WORD_LENGTH];
    int length;
} Word;

void generate_words(Word words[], int count) {
    for (int i = 0; i < count; i++) {
        words[i].length = rand() % MAX_WORD_LENGTH;
        for (int j = 0; j < words[i].length; j++) {
            words[i].word[j] = (char)('a' + rand() % 26);
        }
        words[i].word[words[i].length] = '\0';
    }
}

void print_words(Word words[], int count) {
    for (int i = 0; i < count; i++) {
        printf("%s ", words[i].word);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    Word words[MAX_WORD_COUNT];
    generate_words(words, MAX_WORD_COUNT);

    printf("Enter the following words as quickly as possible:\n");
    print_words(words, MAX_WORD_COUNT);

    char input[MAX_WORD_LENGTH];
    int correct = 0;
    for (int i = 0; i < MAX_WORD_COUNT; i++) {
        printf("Enter word %d: ", i + 1);
        scanf("%s", input);
        if (strcmp(input, words[i].word) == 0) {
            correct++;
        }
    }

    printf("You got %d out of %d words correct (%.2f%%)\n", correct, MAX_WORD_COUNT, (double)correct / MAX_WORD_COUNT * 100);

    return 0;
}