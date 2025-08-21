//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORD_LENGTH 100
#define MAX_LINE_LENGTH 1000
#define MAX_NUM_WORDS 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void init_word_count(WordCount* word_count) {
    memset(word_count, 0, sizeof(WordCount));
}

void add_word(WordCount* word_count, char* word) {
    WordCount* current_word = word_count;
    while (current_word->word[0]!= '\0' && current_word->count >= MAX_NUM_WORDS) {
        current_word++;
    }
    if (current_word->word[0] == '\0') {
        strcpy(current_word->word, word);
    }
    current_word->count++;
}

void print_word_count(WordCount* word_count) {
    WordCount* current_word = word_count;
    while (current_word->word[0]!= '\0') {
        printf("%s: %d\n", current_word->word, current_word->count);
        current_word++;
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    WordCount word_count[MAX_NUM_WORDS];
    init_word_count(word_count);
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        char* word = strtok(line, " \t\n\r\f\v.,;:!?-");
        while (word!= NULL) {
            char* lower_word = malloc(MAX_WORD_LENGTH);
            strcpy(lower_word, word);
            for (int i = 0; i < strlen(lower_word); i++) {
                lower_word[i] = tolower(lower_word[i]);
            }
            add_word(word_count, lower_word);
            free(lower_word);
            word = strtok(NULL, " \t\n\r\f\v.,;:!?-");
        }
    }
    print_word_count(word_count);
    return 0;
}