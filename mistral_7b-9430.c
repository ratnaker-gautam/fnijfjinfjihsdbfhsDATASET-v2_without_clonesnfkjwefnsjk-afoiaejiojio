//MISTRAL-7B DATASET v1.0 Category: Word Frequency Counter ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX_WORDS 10000
#define WORD_LENGTH 50
#define FILE_NAME "input.txt"
typedef struct Word {
    char *word;
    int count;
} Word;
Word words[MAX_WORDS];
int num_words = 0;
void add_word(char *word) {
    for (int i = 0; i < num_words; i++) {
        if (strcasecmp(words[i].word, word) == 0) {
            words[i].count++;
            return;
        }
    }
    Word new_word;
    new_word.word = strdup(word);
    new_word.count = 1;
    words[num_words++] = new_word;
}
void process_line(char *line) {
    char *token = strtok(line, " \t\n\r.,;:!?");
    while (token != NULL) {
        for (int i = 0; i < num_words; i++) {
            if (strcasecmp(words[i].word, token) == 0) {
                words[i].count++;
                break;
            }
        }
        add_word(token);
        token = strtok(NULL, " \t\n\r.,;:!?");
    }
}
int main() {
    FILE *file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file %s\n", FILE_NAME);
        return 1;
    }
    char line[WORD_LENGTH];
    while (fgets(line, WORD_LENGTH, file) != NULL) {
        process_line(line);
    }
    fclose(file);
    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
        free(words[i].word);
    }
    return 0;
}