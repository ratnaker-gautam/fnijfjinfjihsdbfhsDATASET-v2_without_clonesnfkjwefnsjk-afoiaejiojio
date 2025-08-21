//MISTRAL-7B DATASET v1.0 Category: Text processing ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 10000

typedef struct {
    char line[MAX_LINE_LENGTH];
    int line_number;
} Line;

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    FILE *output_file = NULL;
    Line lines[MAX_NUM_LINES];
    int num_lines = 0;
    int i, j, k;
    char temp[MAX_LINE_LENGTH];

    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        perror("Error opening input file");
        return 1;
    }

    output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        perror("Error opening output file");
        fclose(input_file);
        return 1;
    }

    srand(time(NULL));

    while (fgets(lines[num_lines].line, MAX_LINE_LENGTH, input_file) != NULL) {
        lines[num_lines].line_number = num_lines + 1;
        num_lines++;
    }

    for (i = 0; i < num_lines; i++) {
        j = rand() % (num_lines - i) + i;
        strcpy(temp, lines[i].line);
        strcpy(lines[i].line, lines[j].line);
        strcpy(lines[j].line, temp);
    }

    for (i = 0; i < num_lines; i++) {
        fprintf(output_file, "%d %s", lines[i].line_number, lines[i].line);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}