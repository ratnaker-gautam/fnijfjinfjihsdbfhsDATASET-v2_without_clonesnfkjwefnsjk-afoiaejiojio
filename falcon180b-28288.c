//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_WORD_LENGTH 50
#define MAX_WORD_COUNT 1000

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void init_word_count(WordCount* word_count) {
    strcpy(word_count->word, "");
    word_count->count = 0;
}

void add_word(WordCount* word_count, char* word) {
    if (strcmp(word_count->word, word)!= 0) {
        strcpy(word_count->word, word);
        word_count->count = 1;
    } else {
        word_count->count++;
    }
}

void print_word_count(WordCount* word_count) {
    printf("%s: %d\n", word_count->word, word_count->count);
}

void analyze_log_file(FILE* log_file) {
    char line[MAX_LINE_LENGTH];
    char word[MAX_WORD_LENGTH];
    WordCount word_counts[MAX_WORD_COUNT];
    int num_words = 0;
    int i;

    while (fgets(line, MAX_LINE_LENGTH, log_file)!= NULL) {
        num_words = 0;
        init_word_count(&word_counts[num_words]);

        char* token = strtok(line, " ");
        while (token!= NULL) {
            strcpy(word, token);
            add_word(&word_counts[num_words], word);
            num_words++;

            if (num_words >= MAX_WORD_COUNT) {
                break;
            }

            token = strtok(NULL, " ");
        }
    }

    printf("Word Counts:\n");
    for (i = 0; i < num_words; i++) {
        print_word_count(&word_counts[i]);
    }
}

int main() {
    FILE* log_file = fopen("log_file.txt", "r");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    analyze_log_file(log_file);

    fclose(log_file);
    return 0;
}