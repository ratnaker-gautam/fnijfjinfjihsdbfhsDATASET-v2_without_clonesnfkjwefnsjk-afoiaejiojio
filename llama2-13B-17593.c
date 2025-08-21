//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: visionary
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 20

typedef struct {
    char *word;
    int frequency;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int frequency[MAX_WORDS];
} Text;

void init_text(Text *text) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        text->words[i].word = NULL;
        text->frequency[i] = 0;
    }
}

void add_word(Text *text, char *word) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (strcmp(text->words[i].word, word) == 0) {
            text->frequency[i]++;
            break;
        }
    }

    if (i == MAX_WORDS) {
        // Word not found, add it to the list
        text->words[i].word = word;
        text->frequency[i] = 1;
    }
}

void print_text(Text *text) {
    int i;

    for (i = 0; i < MAX_WORDS; i++) {
        if (text->words[i].word != NULL) {
            printf("%s: %d\n", text->words[i].word, text->frequency[i]);
        }
    }
}

int main() {
    Text text;
    char line[MAX_LINE_LENGTH];
    char word[20];
    int i;

    init_text(&text);

    while (fgets(line, MAX_LINE_LENGTH, stdin) != NULL) {
        // Tokenize the line into words
        char *token = strtok(line, " ");
        while (token != NULL && i < MAX_WORDS) {
            strcpy(word, token);
            add_word(&text, word);
            token = strtok(NULL, " ");
            i++;
        }
    }

    print_text(&text);

    return 0;
}