//Falcon-180B DATASET v1.0 Category: File handling ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_LINES 1000

typedef struct {
    char *filename;
    FILE *file;
    int num_lines;
    char **lines;
} File;

int main() {
    char filename[MAX_LINE_LENGTH];
    printf("Enter filename: ");
    scanf("%s", filename);

    File *file = malloc(sizeof(File));
    file->filename = strdup(filename);
    file->file = fopen(filename, "r");
    if (file->file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    file->num_lines = 0;
    file->lines = NULL;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file->file)!= NULL) {
        file->num_lines++;
        file->lines = realloc(file->lines, sizeof(char *) * file->num_lines);
        file->lines[file->num_lines - 1] = strdup(line);
    }

    fclose(file->file);

    printf("Enter number of lines to print:\n");
    int num_lines_to_print;
    scanf("%d", &num_lines_to_print);

    int start_index = (file->num_lines - num_lines_to_print) % file->num_lines;
    for (int i = 0; i < num_lines_to_print; i++) {
        printf("%s\n", file->lines[i + start_index]);
    }

    for (int i = 0; i < file->num_lines; i++) {
        free(file->lines[i]);
    }
    free(file->lines);
    file->lines = NULL;
    file->num_lines = 0;

    fclose(file->file);
    free(file->filename);
    free(file);

    return 0;
}