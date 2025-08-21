//MISTRAL-7B DATASET v1.0 Category: Game ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

void process_line(char *line) {
    int i, j;
    char temp;

    for (i = 0; i < strlen(line) - 1; i++) {
        if (line[i] == ' ' && line[i + 1] == ' ') {
            for (j = i; j < strlen(line) - 1; j++) {
                if (j < i + 1 && line[j] != ' ') {
                    temp = line[i];
                    line[i] = line[j];
                    line[j] = temp;
                }
            }
            i--;
        }
    }
}

int main() {
    FILE *input_file, *output_file;
    char line[MAX_LINE_LENGTH];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file) != NULL) {
        process_line(line);
        fprintf(output_file, "%s", line);
    }

    fclose(input_file);
    fclose(output_file);

    return 0;
}