//Falcon-180B DATASET v1.0 Category: Data recovery tool ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_NAME 100
#define MAX_LINE_LENGTH 100

typedef struct {
    char file_name[MAX_FILE_NAME];
    char line[MAX_LINE_LENGTH];
} Data;

int main() {
    FILE *input_file, *output_file;
    char buffer[MAX_LINE_LENGTH];
    Data data;
    int count = 0;

    input_file = fopen("input_file.txt", "r");
    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    output_file = fopen("output_file.txt", "w");
    if (output_file == NULL) {
        printf("Error: Could not open output file.\n");
        fclose(input_file);
        return 1;
    }

    while (fgets(buffer, sizeof(buffer), input_file)!= NULL) {
        strcpy(data.file_name, "");
        strcpy(data.line, "");

        char *filename_start = strstr(buffer, "FILENAME:");
        if (filename_start!= NULL) {
            char *filename_end = strstr(filename_start, "\n");
            if (filename_end!= NULL) {
                int filename_length = filename_end - filename_start - 9;
                strncpy(data.file_name, filename_start + 9, filename_length);
                data.file_name[filename_length] = '\0';
            }
        }

        char *data_start = strstr(buffer, "DATA:");
        if (data_start!= NULL) {
            char *data_end = strstr(data_start, "\n");
            if (data_end!= NULL) {
                int data_length = data_end - data_start - 5;
                strncpy(data.line, data_start + 5, data_length);
                data.line[data_length] = '\0';
            }
        }

        if (data.file_name[0]!= '\0' && data.line[0]!= '\0') {
            fprintf(output_file, "File: %s\n", data.file_name);
            fprintf(output_file, "Data: %s\n\n", data.line);
            count++;
        }
    }

    printf("Data recovery completed. %d records recovered.\n", count);

    fclose(input_file);
    fclose(output_file);

    return 0;
}