//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 100
#define MAX_LINE_LENGTH 256
#define MAX_WORDS 50
#define MAX_WORD_LENGTH 20

typedef struct {
    char line[MAX_LINE_LENGTH];
} Line;

typedef struct {
    char word[MAX_WORD_LENGTH];
    int count;
} WordCount;

void to_lowercase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

void count_words(Line lines[], int line_count, WordCount word_counts[], int *unique_word_count) {
    for (int i = 0; i < line_count; i++) {
        char *token = strtok(lines[i].line, " ,.!?;:");
        while (token != NULL) {
            to_lowercase(token);
            int found = 0;
            for (int j = 0; j < *unique_word_count; j++) {
                if (strcmp(word_counts[j].word, token) == 0) {
                    word_counts[j].count++;
                    found = 1;
                    break;
                }
            }
            if (!found && *unique_word_count < MAX_WORDS) {
                strcpy(word_counts[*unique_word_count].word, token);
                word_counts[*unique_word_count].count = 1;
                (*unique_word_count)++;
            }
            token = strtok(NULL, " ,.!?;:");
        }
    }
}

void print_word_counts(WordCount word_counts[], int unique_word_count) {
    printf("Word Counts:\n");
    for (int i = 0; i < unique_word_count; i++) {
        printf("%s: %d\n", word_counts[i].word, word_counts[i].count);
    }
}

void read_lines(Line lines[], int *line_count) {
    printf("Enter lines of text (type 'END' to finish):\n");
    while (*line_count < MAX_LINES) {
        fgets(lines[*line_count].line, MAX_LINE_LENGTH, stdin);
        if (strncmp(lines[*line_count].line, "END", 3) == 0) {
            break;
        }
        (*line_count)++;
    }
}

int main() {
    Line lines[MAX_LINES];
    WordCount word_counts[MAX_WORDS];
    int line_count = 0;
    int unique_word_count = 0;

    read_lines(lines, &line_count);
    count_words(lines, line_count, word_counts, &unique_word_count);
    print_word_counts(word_counts, unique_word_count);

    return 0;
}