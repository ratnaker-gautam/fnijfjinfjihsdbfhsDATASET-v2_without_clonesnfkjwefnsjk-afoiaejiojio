//Falcon-180B DATASET v1.0 Category: Text processing ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS 100

typedef struct {
    char *word;
    int frequency;
} WordFrequency;

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    char *line_copy = malloc(MAX_LINE_LENGTH);
    int line_length = 0;

    WordFrequency words[MAX_WORDS];
    int num_words = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_copy = strdup(line);
        char *word = strtok(line_copy, " \t\r\n\f\v\"");

        while (word!= NULL) {
            int i;
            for (i = 0; i < num_words; i++) {
                if (strcmp(word, words[i].word) == 0) {
                    words[i].frequency++;
                    break;
                }
            }

            if (i == num_words) {
                if (num_words == MAX_WORDS) {
                    printf("Error: too many words\n");
                    exit(1);
                }

                words[num_words].word = strdup(word);
                words[num_words].frequency = 1;
                num_words++;
            }

            word = strtok(NULL, " \t\r\n\f\v\"");
        }

        free(line_copy);
        line_copy = NULL;
        line_length = 0;
    }

    fclose(file);

    printf("Word frequency:\n");

    for (int i = 0; i < num_words; i++) {
        printf("%s: %d\n", words[i].word, words[i].frequency);
    }

    return 0;
}