//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 24
#define MAX_CHAR_PER_LINE (MAX_WIDTH / 6)

void print_usage(char *program_name) {
    printf("Usage: %s [input_file] [output_file]\n", program_name);
}

void generate_ascii_art(char *input_file, char *output_file) {
    FILE *input = fopen(input_file, "r");
    if (input == NULL) {
        printf("Error: Cannot open input file.\n");
        exit(1);
    }

    FILE *output = fopen(output_file, "w");
    if (output == NULL) {
        printf("Error: Cannot open output file.\n");
        fclose(input);
        exit(1);
    }

    char line[MAX_WIDTH];
    int line_num = 0;
    int char_num = 0;

    while (fgets(line, MAX_WIDTH, input)!= NULL) {
        int i;
        for (i = 0; i < strlen(line); i++) {
            if (isalpha(line[i])) {
                if (char_num >= MAX_CHAR_PER_LINE) {
                    line_num++;
                    char_num = 0;
                }
                fprintf(output, "%c", toupper(line[i]));
                char_num++;
            }
        }
        fprintf(output, "\n");
        line_num++;
        char_num = 0;
    }

    fclose(input);
    fclose(output);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        print_usage(argv[0]);
        return 1;
    }

    generate_ascii_art(argv[1], argv[2]);

    return 0;
}