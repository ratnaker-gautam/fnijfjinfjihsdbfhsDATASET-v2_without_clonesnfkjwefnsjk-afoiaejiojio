//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 64
#define MAX_STACK_SIZE 256

typedef struct {
    char *word;
    int count;
} WordCount;

void push(WordCount *stack, WordCount wordCount) {
    if (stack->count >= MAX_STACK_SIZE) {
        printf("Stack overflow\n");
        exit(1);
    }
    stack->word = realloc(stack->word, sizeof(char *) * (stack->count+1));
    stack->word[stack->count] = wordCount.word;
    stack->count++;
}

void pop(WordCount *stack) {
    if (stack->count <= 0) {
        printf("Stack underflow\n");
        exit(1);
    }
    stack->count--;
    stack->word = realloc(stack->word, sizeof(char *) * stack->count);
}

int compare(const void *a, const void *b) {
    WordCount *wordCountA = (WordCount *)a;
    WordCount *wordCountB = (WordCount *)b;
    return strcmp(wordCountA->word, wordCountB->word);
}

void sort(WordCount *stack) {
    qsort(stack->word, stack->count, sizeof(char *), compare);
}

int main() {
    FILE *inputFile;
    char line[MAX_LINE_SIZE];
    char *word;
    WordCount wordCount;
    WordCount stack[MAX_STACK_SIZE];
    int i;

    inputFile = fopen("input.txt", "r");
    if (inputFile == NULL) {
        printf("Error opening input file\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, inputFile)!= NULL) {
        word = strtok(line, " \t\n\r\f\v,.!?;:");
        while (word!= NULL) {
            strcpy(wordCount.word, word);
            wordCount.count = 1;
            for (i = 0; i < stack->count; i++) {
                if (strcmp(stack[i].word, wordCount.word) == 0) {
                    stack[i].count++;
                    break;
                }
            }
            if (i == stack->count) {
                push(stack, wordCount);
            }
            word = strtok(NULL, " \t\n\r\f\v,.!?;:");
        }
    }

    fclose(inputFile);

    sort(stack);

    for (i = 0; i < stack->count; i++) {
        printf("%s: %d\n", stack[i].word, stack[i].count);
    }

    return 0;
}