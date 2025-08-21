//Falcon-180B DATASET v1.0 Category: File handling ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100
#define MAX_NUM_LINES 1000

typedef struct {
    char filename[MAX_FILE_NAME_LENGTH];
    char lines[MAX_NUM_LINES][MAX_LINE_LENGTH];
    int num_lines;
} File;

void read_file(File *file);
void write_file(File *file);
void print_lines(File *file);

int main() {
    File file;

    printf("Enter filename: ");
    scanf("%s", file.filename);

    read_file(&file);

    printf("Enter number of lines to remove:\n");
    int num_lines_to_remove;
    scanf("%d", &num_lines_to_remove);

    remove_lines(&file, num_lines_to_remove);

    write_file(&file);

    printf("File updated successfully!\n");

    return 0;
}

void read_file(File *file) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    int i = 0;

    fp = fopen(file->filename, "r");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        strcpy(file->lines[i], line);
        i++;
    }

    file->num_lines = i;

    fclose(fp);
}

void write_file(File *file) {
    FILE *fp;
    int i;

    fp = fopen(file->filename, "w");
    if (fp == NULL) {
        printf("Error opening file!\n");
        exit(1);
    }

    for (i = 0; i < file->num_lines; i++) {
        fprintf(fp, "%s", file->lines[i]);
    }

    fclose(fp);
}

void remove_lines(File *file, int num_lines_to_remove) {
    int i, j;

    for (i = 0, j = 0; i < file->num_lines - num_lines_to_remove; i++, j++) {
        strcpy(file->lines[j], file->lines[i]);
    }

    file->num_lines -= num_lines_to_remove;
}

void print_lines(File *file) {
    int i;

    for (i = 0; i < file->num_lines; i++) {
        printf("%s", file->lines[i]);
    }
}