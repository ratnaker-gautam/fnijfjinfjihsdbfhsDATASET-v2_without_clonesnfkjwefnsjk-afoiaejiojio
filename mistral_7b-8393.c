//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WORDS 10
#define WORD_LENGTH 20
#define LINE_LENGTH 1024

typedef struct {
    char word[WORD_LENGTH];
    int count;
} WordCount;

void init_word_count(WordCount *word_counts, int num_words) {
    for (int i = 0; i < num_words; i++) {
        strcpy(word_counts[i].word, "");
        word_counts[i].count = 0;
    }
}

bool match_word(const char *line, const char *word, int *index) {
    char *line_copy = malloc(strlen(line) + 1);
    strcpy(line_copy, line);

    char *token = strtok(line_copy, " ");
    int pos = 0;

    while (token != NULL && strcmp(token, word) != 0) {
        token = strtok(NULL, " ");
        pos += strlen(token) + 1;
    }

    if (token == NULL) {
        free(line_copy);
        return false;
    }

    *index = pos;
    free(line_copy);
    return true;
}

void process_line(const char *line, WordCount *word_counts, int num_words) {
    int index;
    char word[WORD_LENGTH];

    char *token = strtok(line, " ");
    while (token != NULL && num_words > 0) {
        strcpy(word, token);
        if (match_word(line, word, &index)) {
            word_counts[strlen(word)].count++;
        }

        token = strtok(NULL, " ");
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        perror("Error opening logfile");
        return 1;
    }

    WordCount word_counts[MAX_WORDS];
    init_word_count(word_counts, MAX_WORDS);

    char line[LINE_LENGTH];
    while (fgets(line, sizeof(line), log_file)) {
        process_line(line, word_counts, MAX_WORDS);
    }

    fclose(log_file);

    printf("Word counts:\n");
    for (int i = 0; i < MAX_WORDS; i++) {
        if (word_counts[i].count > 0) {
            printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
        }
    }

    return 0;
}