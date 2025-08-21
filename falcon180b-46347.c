//Falcon-180B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

int main() {
    FILE *file_in, *file_out;
    char line[MAX_LINE_LENGTH];
    char *lines[MAX_NUM_LINES];
    int num_lines = 0;
    int i;

    // Open input file
    file_in = fopen("input.txt", "r");

    if (file_in == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    // Read lines from input file
    while (fgets(line, MAX_LINE_LENGTH, file_in)!= NULL) {
        if (num_lines >= MAX_NUM_LINES) {
            printf("Error: Too many lines in input file.\n");
            exit(1);
        }
        lines[num_lines] = strdup(line);
        num_lines++;
    }

    // Close input file
    fclose(file_in);

    // Open output file
    file_out = fopen("output.txt", "w");

    if (file_out == NULL) {
        printf("Error opening output file.\n");
        exit(1);
    }

    // Write lines to output file
    for (i = 0; i < num_lines; i++) {
        fprintf(file_out, "%s", lines[i]);
    }

    // Close output file
    fclose(file_out);

    return 0;
}