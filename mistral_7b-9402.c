//MISTRAL-7B DATASET v1.0 Category: File handling ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define INPUT_FILE "input.txt"
#define OUTPUT_FILE "output.txt"

void process_line(char line[], FILE *output) {
    char *word = strtok(line, " ");
    while (word != NULL) {
        for (int i = 0; word[i] != '\0'; i++) {
            if (isalpha(word[i])) {
                putc(toupper(word[i]), output);
            } else {
                putc(word[i], output);
            }
        }
        word = strtok(NULL, " ");
    }
    putc('\n', output);
}

int main(int argc, char *argv[]) {
    FILE *input, *output;
    char line[MAX_LINE_LENGTH];

    if (argc != 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    input = fopen(INPUT_FILE, "r");
    if (input == NULL) {
        perror("Error opening input file.");
        exit(EXIT_FAILURE);
    }

    output = fopen(OUTPUT_FILE, "w");
    if (output == NULL) {
        perror("Error opening output file.");
        fclose(input);
        exit(EXIT_FAILURE);
    }

    while (fgets(line, MAX_LINE_LENGTH, input) != NULL) {
        process_line(line, output);
    }

    fclose(input);
    fclose(output);

    printf("Processed %s and saved the result to %s.\n", INPUT_FILE, OUTPUT_FILE);

    return EXIT_SUCCESS;
}