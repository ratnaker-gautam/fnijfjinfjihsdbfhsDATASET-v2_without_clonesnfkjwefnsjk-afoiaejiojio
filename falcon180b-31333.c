//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORD_LENGTH 32

typedef struct {
    char word[MAX_WORD_LENGTH + 1];
    int count;
} WordCount;

void initialize_word_count(WordCount *word_count) {
    memset(word_count, 0, sizeof(WordCount));
}

void increment_word_count(WordCount *word_count, char *word) {
    int i;
    for (i = 0; i < MAX_WORD_LENGTH && word[i]!= '\0'; ++i) {
        if (isalpha(word[i])) {
            word[i] = tolower(word[i]);
        }
    }
    if (i == MAX_WORD_LENGTH) {
        printf("Error: word \"%s\" is too long\n", word);
        exit(1);
    }
    for (i = 0; i < MAX_LINE_LENGTH && word_count->word[i]!= '\0'; ++i) {
        if (strcmp(word_count->word, word) == 0) {
            word_count->count++;
            return;
        }
    }
    strcpy(word_count->word, word);
    word_count->count = 1;
}

void print_word_count(WordCount *word_count) {
    int i;
    for (i = 0; i < MAX_LINE_LENGTH && word_count->word[i]!= '\0'; ++i) {
        printf("%s %d\n", word_count->word, word_count->count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_count;
    initialize_word_count(&word_count);
    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error: could not open file \"example.txt\"\n");
        exit(1);
    }
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *word;
        char *token = strtok(line, ",.?!;:");
        while (token!= NULL) {
            word = strdup(token);
            increment_word_count(&word_count, word);
            free(word);
            token = strtok(NULL, ",.?!;:");
        }
    }
    fclose(file);
    print_word_count(&word_count);
    return 0;
}