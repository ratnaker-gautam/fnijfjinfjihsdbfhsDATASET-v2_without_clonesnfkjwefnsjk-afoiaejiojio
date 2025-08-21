//GPT-4o-mini DATASET v1.0 Category: Word Count Tool ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    int lines;
    int words;
    int characters;
} CountResults;

CountResults count_text(const char *source) {
    CountResults results = {0, 0, 0};
    FILE *file = fopen(source, "r");
    if (file == NULL) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    int in_word = 0;

    while (fgets(line, sizeof(line), file)) {
        results.lines++;
        results.characters += strlen(line);
        
        for (int i = 0; line[i] != '\0'; i++) {
            if (isspace(line[i])) {
                if (in_word) {
                    results.words++;
                    in_word = 0;
                }
            } else {
                in_word = 1;
            }
        }
        if (in_word) {
            results.words++;
            in_word = 0;
        }
    }

    fclose(file);
    return results;
}

void print_results(const CountResults *results) {
    printf("Your input summary:\n");
    printf("--------------------\n");
    printf("| Lines:      %d    |\n", results->lines);
    printf("| Words:      %d    |\n", results->words);
    printf("| Characters: %d    |\n", results->characters);
    printf("--------------------\n");
}

void display_usage() {
    printf("Usage: wordcount [filename]\n");
    printf("If no filename is provided, reads from stdin.\n");
}

int main(int argc, char *argv[]) {
    CountResults results;

    if (argc < 2) {
        printf("Reading input from stdin. Type your text (CTRL+D to end):\n");

        results = (CountResults){0, 0, 0};
        char line[MAX_LINE_LENGTH];

        while (fgets(line, sizeof(line), stdin)) {
            results.lines++;
            results.characters += strlen(line);

            int in_word = 0;
            for (int i = 0; line[i] != '\0'; i++) {
                if (isspace(line[i])) {
                    if (in_word) {
                        results.words++;
                        in_word = 0;
                    }
                } else {
                    in_word = 1;
                }
            }
            if (in_word) {
                results.words++;
            }
        }
    } else {
        results = count_text(argv[1]);
    }

    print_results(&results);
    return EXIT_SUCCESS;
}