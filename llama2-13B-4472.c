//LLAMA2-13B DATASET v1.0 Category: Game ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_WORD_LENGTH 20
#define MAX_SENTENCE_LENGTH 50
#define MAX_STACK_SIZE 100

typedef struct {
    char *word;
    int frequency;
} word_t;

typedef struct {
    word_t words[MAX_STACK_SIZE];
    int top;
} sentence_t;

void print_sentence(sentence_t *sentence);
void push_word(sentence_t *sentence, char *word);
void pop_word(sentence_t *sentence);

int main() {
    sentence_t *sentence = (sentence_t *)calloc(1, sizeof(sentence_t));
    char word[MAX_WORD_LENGTH];
    int i, j, k;

    // Generate a random sentence
    for (i = 0; i < MAX_SENTENCE_LENGTH; i++) {
        word[0] = 'a' + (rand() % 26);
        word[1] = ' ';
        for (j = 1; j < MAX_WORD_LENGTH; j++) {
            word[j] = 'a' + (rand() % 26);
        }
        push_word(sentence, word);
    }

    // Print the sentence
    print_sentence(sentence);

    // Pop words from the stack and print them
    while (sentence->top > 0) {
        pop_word(sentence);
        printf("Popped word: %s\n", sentence->words[sentence->top].word);
    }

    free(sentence);
    return 0;
}

void print_sentence(sentence_t *sentence) {
    int i;

    for (i = 0; i < sentence->top; i++) {
        printf("%s ", sentence->words[i].word);
    }
    printf("\n");
}

void push_word(sentence_t *sentence, char *word) {
    int i;

    for (i = 0; i < sentence->top; i++) {
        if (strcmp(sentence->words[i].word, word) > 0) {
            break;
        }
    }
    if (i == sentence->top) {
        sentence->words[i].word = word;
        sentence->words[i].frequency = 1;
        sentence->top++;
    } else {
        int j = i;
        while (j < sentence->top && strcmp(sentence->words[j].word, word) < 0) {
            j++;
        }
        sentence->words[j].word = word;
        sentence->words[j].frequency = 1;
        while (j < sentence->top && sentence->words[j].frequency == 1) {
            j++;
        }
        sentence->top++;
    }
}

void pop_word(sentence_t *sentence) {
    int i = sentence->top - 1;

    sentence->words[i].frequency--;
    if (sentence->words[i].frequency == 0) {
        sentence->top--;
        memmove(sentence->words + i, sentence->words + i + 1, (sentence->top - i) * sizeof(word_t));
        free(sentence->words[i].word);
    }
}