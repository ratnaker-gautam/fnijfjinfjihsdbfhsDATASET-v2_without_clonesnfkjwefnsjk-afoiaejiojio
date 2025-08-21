//Falcon-180B DATASET v1.0 Category: Hexadecimal Converter ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LEN 1000
#define MAX_LINE_NUM 1000

char *lines[MAX_LINE_NUM];
int num_lines = 0;

void read_lines(FILE *fp) {
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        lines[num_lines++] = strdup(line);
    }
}

void print_lines() {
    for (int i = 0; i < num_lines; i++) {
        printf("%s", lines[i]);
    }
}

int main(int argc, char **argv) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *in_file = fopen(argv[1], "r");
    if (in_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    read_lines(in_file);
    fclose(in_file);

    FILE *out_file = fopen(argv[2], "w");
    if (out_file == NULL) {
        printf("Error: Could not open output file.\n");
        return 1;
    }

    for (int i = 0; i < num_lines; i++) {
        char *line = lines[i];
        while (*line!= '\0') {
            char c = *line;
            if (isxdigit(c)) {
                fprintf(out_file, "\\x%02x", (unsigned char)c);
            } else {
                fprintf(out_file, "%c", c);
            }
            line++;
        }
        fprintf(out_file, "\n");
    }

    fclose(out_file);
    return 0;
}