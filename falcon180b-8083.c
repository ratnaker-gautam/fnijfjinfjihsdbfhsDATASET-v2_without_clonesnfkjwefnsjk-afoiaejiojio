//Falcon-180B DATASET v1.0 Category: File handling ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 50
#define MAX_NUM_LINES 1000

typedef struct {
    char file_name[MAX_FILE_NAME_LENGTH];
    char lines[MAX_NUM_LINES][MAX_LINE_LENGTH];
    int num_lines;
} File;

void read_file(File* file) {
    FILE* fp = fopen(file->file_name, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", file->file_name);
        exit(1);
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        strcat(file->lines[file->num_lines], line);
        file->num_lines++;
    }

    fclose(fp);
}

void write_file(File* file) {
    FILE* fp = fopen(file->file_name, "w");
    if (fp == NULL) {
        printf("Error: Could not open file %s for writing\n", file->file_name);
        exit(1);
    }

    for (int i = 0; i < file->num_lines; i++) {
        fprintf(fp, "%s", file->lines[i]);
    }

    fclose(fp);
}

void display_file(File* file) {
    for (int i = 0; i < file->num_lines; i++) {
        printf("%s", file->lines[i]);
    }
}

int main() {
    File file;
    strcpy(file.file_name, "example.txt");

    read_file(&file);
    display_file(&file);

    write_file(&file);

    return 0;
}