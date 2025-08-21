//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LEN 1000

typedef struct {
    char *text;
    int len;
} line_t;

line_t lines[MAX_LINES];
int num_lines = 0;

void add_line(char *text) {
    if (num_lines >= MAX_LINES) {
        printf("Error: Too many lines.\n");
        exit(1);
    }
    line_t *line = &lines[num_lines];
    line->text = strdup(text);
    line->len = strlen(text);
    num_lines++;
}

void generate_art(FILE *output) {
    int max_width = 0;
    for (int i = 0; i < num_lines; i++) {
        if (lines[i].len > max_width) {
            max_width = lines[i].len;
        }
    }

    int num_spaces = (max_width - 4) / 2;
    for (int i = 0; i < num_lines; i++) {
        line_t *line = &lines[i];
        int num_padding_spaces = num_spaces - (line->len - 2) / 2;
        fprintf(output, "%*s%s\n", num_padding_spaces, "", line->text);
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, input)!= NULL) {
        add_line(line);
    }
    fclose(input);

    char *output_filename = malloc(strlen(argv[1]) + 5);
    strcpy(output_filename, argv[1]);
    strcat(output_filename, ".txt");

    FILE *output = fopen(output_filename, "w");
    if (output == NULL) {
        printf("Error: Could not open output file.\n");
        free(output_filename);
        return 1;
    }

    generate_art(output);
    fclose(output);

    for (int i = 0; i < num_lines; i++) {
        free(lines[i].text);
    }

    free(output_filename);
    return 0;
}