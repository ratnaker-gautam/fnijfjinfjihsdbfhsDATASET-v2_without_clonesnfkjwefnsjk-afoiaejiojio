//Falcon-180B DATASET v1.0 Category: Text processing ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_count(WordCount *word_count) {
    word_count->count = 0;
    memset(word_count->word, 0, MAX_WORD_LENGTH);
}

void increment_word_count(WordCount *word_count) {
    word_count->count++;
}

void update_word(char *word, WordCount *word_count) {
    int i = 0;
    while (i < strlen(word) && i < MAX_WORD_LENGTH - 1) {
        if (isalpha(word[i])) {
            word_count->word[i] = toupper(word[i]);
            i++;
        } else {
            break;
        }
    }
    word_count->word[i] = '\0';
}

void print_word_count(const WordCount *word_count) {
    printf("Word: %s\n", word_count->word);
    printf("Count: %d\n", word_count->count);
}

void process_line(char *line, WordCount *word_count) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        update_word(word, word_count);
        increment_word_count(word_count);
        word = strtok(NULL, " ");
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    WordCount word_count;

    initialize_word_count(&word_count);

    file = fopen("example.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        process_line(line, &word_count);
    }

    fclose(file);

    print_word_count(&word_count);

    return 0;
}