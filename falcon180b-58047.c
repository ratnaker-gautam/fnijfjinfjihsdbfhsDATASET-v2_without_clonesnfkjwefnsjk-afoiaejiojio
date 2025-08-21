//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE 256

typedef enum {
    RED,
    GREEN,
    BLUE,
    YELLOW,
    ORANGE,
    PURPLE,
    WHITE,
    BLACK
} Color;

void print_color(Color color, char *text) {
    printf("\033[1;%dm%s\033[0m", color, text);
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char line[MAX_LINE];
    while (fgets(line, MAX_LINE, input_file)!= NULL) {
        char *token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "RED") == 0) {
                print_color(RED, token);
            } else if (strcmp(token, "GREEN") == 0) {
                print_color(GREEN, token);
            } else if (strcmp(token, "BLUE") == 0) {
                print_color(BLUE, token);
            } else if (strcmp(token, "YELLOW") == 0) {
                print_color(YELLOW, token);
            } else if (strcmp(token, "ORANGE") == 0) {
                print_color(ORANGE, token);
            } else if (strcmp(token, "PURPLE") == 0) {
                print_color(PURPLE, token);
            } else if (strcmp(token, "WHITE") == 0) {
                print_color(WHITE, token);
            } else if (strcmp(token, "BLACK") == 0) {
                print_color(BLACK, token);
            } else {
                fprintf(output_file, "%s ", token);
            }
            token = strtok(NULL, " ");
        }
        fprintf(output_file, "\n");
    }

    fclose(input_file);
    fclose(output_file);

    printf("Conversion completed successfully!\n");
    return 0;
}