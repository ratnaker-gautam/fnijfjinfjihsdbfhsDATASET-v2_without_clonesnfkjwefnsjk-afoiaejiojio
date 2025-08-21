//Falcon-180B DATASET v1.0 Category: File handling ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_FILE_NAME_LENGTH 100
#define MAX_NUM_LINES 100000

typedef struct {
    char *filename;
    int num_lines;
    char **lines;
} File;

File *open_file(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'\n", filename);
        exit(1);
    }

    File *file = malloc(sizeof(File));
    file->filename = strdup(filename);
    file->num_lines = 0;
    file->lines = NULL;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        file->num_lines++;
        file->lines = realloc(file->lines, sizeof(char *) * file->num_lines);
        file->lines[file->num_lines - 1] = strdup(line);
    }

    fclose(fp);
    return file;
}

void close_file(File *file) {
    for (int i = 0; i < file->num_lines; i++) {
        free(file->lines[i]);
    }
    free(file->lines);
    free(file->filename);
    free(file);
}

void print_file(const File *file) {
    for (int i = 0; i < file->num_lines; i++) {
        printf("%s", file->lines[i]);
    }
}

int main() {
    char input[MAX_LINE_LENGTH];
    while (fgets(input, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (strcmp(input, "OPEN") == 0) {
            printf("Enter filename: ");
            char filename[MAX_FILE_NAME_LENGTH];
            fgets(filename, MAX_FILE_NAME_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = '\0';

            File *file = open_file(filename);
            print_file(file);
            close_file(file);
        } else if (strcmp(input, "EXIT") == 0) {
            break;
        } else {
            printf("Invalid command\n");
        }
    }

    return 0;
}