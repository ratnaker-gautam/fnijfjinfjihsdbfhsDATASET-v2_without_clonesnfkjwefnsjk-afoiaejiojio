//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25
#define CHAR_SET_SIZE 95

char char_set[CHAR_SET_SIZE] = "!\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";

void print_usage(char* program_name) {
    printf("Usage: %s [input_file] [output_file]\n", program_name);
}

void generate_ascii_art(char* input_file, char* output_file) {
    FILE* input = fopen(input_file, "r");
    if (input == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    FILE* output = fopen(output_file, "w");
    if (output == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input);
        exit(1);
    }

    char line[MAX_WIDTH];
    int line_num = 0;
    int char_num = 0;

    while (fgets(line, MAX_WIDTH, input)!= NULL) {
        int line_len = strlen(line);
        if (line_len > MAX_WIDTH) {
            printf("Warning: Line truncated.\n");
            line_len = MAX_WIDTH;
        }

        for (int i = 0; i < line_len; i++) {
            if (isalpha(line[i])) {
                fprintf(output, "%c", toupper(line[i]));
            } else {
                fprintf(output, "%c", line[i]);
            }
        }

        fprintf(output, "\n");
        line_num++;
        char_num += line_len;

        if (line_num >= MAX_HEIGHT) {
            printf("Warning: Reached maximum height.\n");
            break;
        }
    }

    fclose(input);
    fclose(output);

    printf("ASCII art generated in %s.\n", output_file);
}

int main(int argc, char* argv[]) {
    if (argc!= 3) {
        print_usage(argv[0]);
        return 1;
    }

    generate_ascii_art(argv[1], argv[2]);

    return 0;
}