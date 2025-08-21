//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_WORDS_PER_LINE 32
#define MAX_NUM_LINES 65536

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    char line[MAX_LINE_LENGTH] = {0};
    char words[MAX_WORDS_PER_LINE][MAX_WORDS_PER_LINE] = {0};
    char delimiter[] = ",;:\\/\\\\";
    int num_words = 0;
    size_t delimiter_len = strlen(delimiter);

    if (argc < 3) {
        fprintf(stderr, "Usage: %s <input_file> <output_file> [delimiter]\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file.");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file.");
        fclose(input_file);
        return 1;
    }

    if (argc > 3) {
        strncpy(delimiter, argv[3], delimiter_len);
    }

    while (fgets(line, sizeof(line), input_file) != NULL) {
        num_words = 0;
        char *token = strtok(line, delimiter);
        while (token != NULL) {
            if (num_words < MAX_WORDS_PER_LINE) {
                strcpy(words[num_words], token);
                for (size_t i = 0; i < strlen(token); i++) {
                    words[num_words][i] = toupper((unsigned char)words[num_words][i]);
                }
            } else {
                fprintf(output_file, "\n%s", line);
                num_words = 0;
                strcpy(line, token);
                strcpy(words[num_words], token);
            }
            token = strtok(NULL, delimiter);
            num_words++;
        }

        for (int i = 0; i < num_words; i++) {
            fprintf(output_file, " %s", words[i]);
        }
        fprintf(output_file, "\n");
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}