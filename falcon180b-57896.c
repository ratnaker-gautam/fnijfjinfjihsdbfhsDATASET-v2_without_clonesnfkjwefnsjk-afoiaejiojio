//Falcon-180B DATASET v1.0 Category: File handling ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

void read_file(FILE *file, char *buffer, int max_length) {
    int ch;
    int length = 0;

    while ((ch = fgetc(file))!= EOF) {
        if (length >= max_length - 1) {
            buffer[length] = '\0';
            break;
        }
        if (isalpha(ch)) {
            buffer[length++] = tolower(ch);
        }
    }
    buffer[length] = '\0';
}

void write_file(FILE *file, char *buffer) {
    fputs(buffer, file);
    fputc('\n', file);
}

int main() {
    FILE *input_file, *output_file;
    char input_buffer[MAX_LINE_LENGTH];
    char output_buffer[MAX_LINE_LENGTH];

    input_file = fopen("input.txt", "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        exit(1);
    }

    output_file = fopen("output.txt", "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        fclose(input_file);
        exit(1);
    }

    while (fgets(input_buffer, MAX_LINE_LENGTH, input_file)!= NULL) {
        read_file(input_file, input_buffer, MAX_LINE_LENGTH);
        strcpy(output_buffer, input_buffer);
        for (int i = strlen(output_buffer) - 1; i >= 0; i--) {
            output_buffer[i] = toupper(output_buffer[i]);
        }
        write_file(output_file, output_buffer);
    }

    fclose(input_file);
    fclose(output_file);

    printf("Done.\n");
    return 0;
}