//Falcon-180B DATASET v1.0 Category: Browser Plugin ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void initialize_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        strcpy(word_counts[i].word, "");
        word_counts[i].count = 0;
    }
}

void process_line(char *line, WordCount *word_counts) {
    char *word = strtok(line, " ");
    while (word!= NULL) {
        int word_length = strlen(word);
        if (word_length > MAX_WORD_LENGTH) {
            word_length = MAX_WORD_LENGTH;
        }
        strncpy(word_counts[hash(word) % MAX_WORDS].word, word, word_length);
        word_counts[hash(word) % MAX_WORDS].count++;
        word = strtok(NULL, " ");
    }
}

int hash(char *word) {
    int hash_value = 0;
    int power = 1;
    for (int i = 0; i < strlen(word); i++) {
        hash_value += tolower(word[i]) * power;
        power *= 31;
    }
    return hash_value;
}

void display_word_counts(WordCount *word_counts) {
    for (int i = 0; i < MAX_WORDS; i++) {
        if (strcmp(word_counts[i].word, "")!= 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }
}

int main() {
    char line[1000];
    WordCount word_counts[MAX_WORDS];
    initialize_word_counts(word_counts);
    while (fgets(line, sizeof(line), stdin)!= NULL) {
        process_line(line, word_counts);
    }
    display_word_counts(word_counts);
    return 0;
}