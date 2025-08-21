//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

void process_line(char *line, int line_number) {
    char *words[MAX_WORDS];
    int word_count = 0;

    char *token = strtok(line, " \t\n");
    while (token != NULL && word_count < MAX_WORDS) {
        words[word_count++] = token;
        token = strtok(NULL, " \t\n");
    }

    printf("Line %d: %d words\n", line_number, word_count);
    
    for (int i = 0; i < word_count; i++) {
        printf(" Word %d: \"%s\"\n", i + 1, words[i]);
    }
}

void count_occurrences(FILE *file) {
    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    int word_occurrences[MAX_WORDS] = {0};
    char *words[MAX_WORDS];

    while (fgets(line, sizeof(line), file)) {
        line_number++;
        char *token = strtok(line, " \t\n");
        while (token != NULL && word_occurrences[line_number] < MAX_WORDS) {
            for (int j = 0; j < word_occurrences[line_number]; j++) {
                if (strcmp(words[j], token) == 0) {
                    break;
                }
                if (j == word_occurrences[line_number] - 1) {
                    words[word_occurrences[line_number]++] = token;
                }
            }
            token = strtok(NULL, " \t\n");
        }
        
        printf("Processed line %d\n", line_number);
    }

    printf("\nWord Counts:\n");
    for (int i = 0; i < word_occurrences[line_number]; i++) {
        printf(" \"%s\": %d\n", words[i], word_occurrences[i]);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;
    
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        process_line(line, line_number);
    }

    rewind(file);
    count_occurrences(file);

    fclose(file);
    return 0;
}