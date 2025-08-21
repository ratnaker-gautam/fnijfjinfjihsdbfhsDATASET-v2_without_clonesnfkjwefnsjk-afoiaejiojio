//Falcon-180B DATASET v1.0 Category: String manipulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define MAX_WORDS 50
#define MAX_CHARS 1000

typedef struct {
    char *word;
    int length;
} Word;

char input_string[MAX_LENGTH];
char *delimiters = ",.?!;:\"'";
int num_words = 0;
Word *words = NULL;

void read_input() {
    printf("Enter a string: ");
    fgets(input_string, MAX_LENGTH, stdin);
    input_string[strcspn(input_string, "\n")] = '\0';
}

void tokenize() {
    char *token = strtok(input_string, delimiters);
    while (token!= NULL) {
        num_words++;
        if (num_words == 1) {
            words = (Word *)malloc(sizeof(Word));
        } else {
            words = (Word *)realloc(words, sizeof(Word) * num_words);
        }
        words[num_words - 1].word = strdup(token);
        words[num_words - 1].length = strlen(token);
        token = strtok(NULL, delimiters);
    }
}

void print_words() {
    for (int i = 0; i < num_words; i++) {
        printf("%s (%d)\n", words[i].word, words[i].length);
    }
}

void free_memory() {
    for (int i = 0; i < num_words; i++) {
        free(words[i].word);
    }
    free(words);
}

int main() {
    read_input();
    tokenize();
    print_words();
    free_memory();
    return 0;
}