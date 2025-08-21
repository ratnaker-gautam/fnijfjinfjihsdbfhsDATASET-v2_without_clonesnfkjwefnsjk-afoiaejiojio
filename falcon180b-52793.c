//Falcon-180B DATASET v1.0 Category: File handling ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_FILE_NAME_LENGTH 64
#define MAX_NUMBER_OF_LINES 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    int number_of_lines;
    char lines[MAX_NUMBER_OF_LINES][MAX_LINE_LENGTH];
} file_t;

void read_file(file_t *file) {
    FILE *fp = fopen(file->file_name, "r");

    if (fp == NULL) {
        printf("Error: Could not open file %s\n", file->file_name);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    int count = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        strcpy(file->lines[count], line);
        count++;
    }

    fclose(fp);
}

void write_file(file_t *file) {
    FILE *fp = fopen(file->file_name, "w");

    if (fp == NULL) {
        printf("Error: Could not open file %s\n", file->file_name);
        exit(1);
    }

    int count = 0;

    while (file->lines[count]!= NULL) {
        fprintf(fp, "%s", file->lines[count]);
        count++;
    }

    fclose(fp);
}

void print_file(file_t *file) {
    int count = 0;

    while (file->lines[count]!= NULL) {
        printf("%s", file->lines[count]);
        count++;
    }
}

int main() {
    file_t file;

    strcpy(file.file_name, "test.txt");
    file.number_of_lines = 0;

    read_file(&file);
    printf("Contents of file:\n");
    print_file(&file);

    file.number_of_lines++;
    strcpy(file.lines[file.number_of_lines - 1], "This is a new line!");

    write_file(&file);
    printf("\n");
    print_file(&file);

    return 0;
}