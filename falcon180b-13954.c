//Falcon-180B DATASET v1.0 Category: File Synchronizer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1000
#define MAX_NUM_LINES 1000

typedef struct {
    char data[MAX_LINE_LENGTH];
    int length;
} Line;

typedef struct {
    Line lines[MAX_NUM_LINES];
    int num_lines;
} File;

void read_file(const char *filename, File *file) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    int line_num = 0;
    char buffer[MAX_LINE_LENGTH];
    while (fgets(buffer, MAX_LINE_LENGTH, fp)!= NULL) {
        Line line = {.data = buffer,.length = strlen(buffer) };
        file->lines[line_num] = line;
        line_num++;
    }

    file->num_lines = line_num;
    fclose(fp);
}

void write_file(const char *filename, const File *file) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    for (int i = 0; i < file->num_lines; i++) {
        fprintf(fp, "%s", file->lines[i].data);
    }

    fclose(fp);
}

void synchronize_files(const char *file1_name, const char *file2_name) {
    File file1 = { 0 };
    File file2 = { 0 };

    read_file(file1_name, &file1);
    read_file(file2_name, &file2);

    int num_common_lines = 0;
    for (int i = 0; i < file1.num_lines && i < file2.num_lines; i++) {
        if (strcmp(file1.lines[i].data, file2.lines[i].data) == 0) {
            num_common_lines++;
        }
    }

    printf("Number of common lines: %d\n", num_common_lines);

    write_file("common_lines.txt", &file1);
}

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <file1> <file2>\n", argv[0]);
        return 1;
    }

    synchronize_files(argv[1], argv[2]);

    return 0;
}