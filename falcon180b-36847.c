//Falcon-180B DATASET v1.0 Category: HTML beautifier ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024

// Function prototypes
void beautify(FILE *input_file, FILE *output_file);
void indent(int depth, FILE *output_file);
int get_depth(char *line);

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    beautify(input_file, output_file);

    fclose(input_file);
    fclose(output_file);

    return 0;
}

void beautify(FILE *input_file, FILE *output_file) {
    char line[MAX_LINE_LENGTH];
    int depth = 0;

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        int i = 0;
        while (isspace(line[i])) {
            i++;
        }
        if (line[i] == '<') {
            depth++;
        } else if (line[i] == '>') {
            depth--;
        }
        if (depth == 0) {
            fprintf(output_file, "%s", line);
        } else {
            indent(depth, output_file);
            fprintf(output_file, "%s", line);
        }
    }
}

void indent(int depth, FILE *output_file) {
    for (int i = 0; i < depth * 4; i++) {
        fprintf(output_file, " ");
    }
}

int get_depth(char *line) {
    int depth = 0;
    for (int i = 0; i < strlen(line); i++) {
        if (line[i] == '<') {
            depth++;
        } else if (line[i] == '>') {
            depth--;
        }
    }
    return depth;
}