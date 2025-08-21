//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define KEYWORD_COUNT 5
const char *keywords[KEYWORD_COUNT] = {"linux", "kernel", "git", "patch", "contributor"};

int main(int argc, char *argv[]) {
    FILE *input = NULL, *output = NULL;
    char line[1024];
    size_t line_len;
    int filter_line = 0;

    if (argc != 3) {
        printf("Usage: %s input.txt output.txt\n", argv[0]);
        return 1;
    }

    input = fopen(argv[1], "r");
    if (!input) {
        perror("Error opening input file");
        return 1;
    }

    output = fopen(argv[2], "w");
    if (!output) {
        perror("Error opening output file");
        fclose(input);
        return 1;
    }

    while (fgets(line, sizeof(line), input)) {
        line_len = strlen(line);

        filter_line = 1;
        for (int i = 0; i < KEYWORD_COUNT; ++i) {
            size_t keyword_len = strlen(keywords[i]);

            if (line_len >= keyword_len && strncmp(line, keywords[i], keyword_len) == 0) {
                // Skip the line if a keyword is found
                filter_line = 0;
                break;
            }
        }

        // Write the line to the output file if it's not filtered
        if (filter_line) {
            size_t new_len = strlen(line);
            while (line[new_len - 1] == '\n') {
                line[new_len - 1] = '\0';
                new_len--;
            }
            fprintf(output, "%s\n", line);
        }
    }

    fclose(input);
    fclose(output);

    return 0;
}