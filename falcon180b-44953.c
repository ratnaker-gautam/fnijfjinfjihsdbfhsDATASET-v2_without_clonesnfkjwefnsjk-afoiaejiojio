//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    char line[1024];
    int line_number = 1;
    while (fgets(line, sizeof(line), input_file)!= NULL) {
        char *token = strtok(line, " \t\r\n");
        while (token!= NULL) {
            int length = strlen(token);
            int i;
            for (i = 0; i < length; i++) {
                if (isalpha(token[i])) {
                    fprintf(output_file, "%c", toupper(token[i]));
                } else {
                    fprintf(output_file, "%c", token[i]);
                }
            }
            fprintf(output_file, " ");
            token = strtok(NULL, " \t\r\n");
        }
        fprintf(output_file, "\n");
        line_number++;
    }

    fclose(input_file);
    fclose(output_file);

    printf("Conversion complete. %d lines processed.\n", line_number);

    return 0;
}