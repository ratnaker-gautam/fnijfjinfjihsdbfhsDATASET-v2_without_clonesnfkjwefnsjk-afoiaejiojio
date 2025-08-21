//Falcon-180B DATASET v1.0 Category: File handling ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    FILE *file;
    int line_number;
} File;

File *open_file(const char *filename) {
    File *file = (File *) malloc(sizeof(File));

    file->filename = strdup(filename);
    file->file = fopen(filename, "r");

    if (file->file == NULL) {
        printf("Error opening file: %s\n", filename);
        exit(1);
    }

    file->line_number = 0;

    return file;
}

void close_file(File *file) {
    fclose(file->file);
    free(file->filename);
    free(file);
}

char *read_line(File *file) {
    char *line = NULL;
    int length = 0;

    while (fgets(file->filename, MAX_LINE_LENGTH, file->file)!= NULL) {
        length = strlen(file->filename);

        if (length > 0 && file->filename[length - 1] == '\n') {
            file->filename[length - 1] = '\0';
        }

        line = strdup(file->filename);
        file->line_number++;

        break;
    }

    return line;
}

int main() {
    int choice;
    char filename[MAX_LINE_LENGTH];
    File *file;

    do {
        printf("Enter the filename: ");
        scanf("%s", filename);

        file = open_file(filename);

        while ((choice = menu())!= 4) {
            switch (choice) {
                case 1:
                    printf("Current line: %s\n", read_line(file));
                    break;
                case 2:
                    printf("Enter the new line: ");
                    scanf("%s", filename);
                    fprintf(file->file, "%s", filename);
                    break;
                case 3:
                    rewind(file->file);
                    break;
                default:
                    printf("Invalid choice\n");
            }
        }

        close_file(file);
    } while (1);

    return 0;
}

int menu() {
    int choice;

    printf("\n1. Read line\n");
    printf("2. Append line\n");
    printf("3. Rewind file\n");
    printf("4. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    return choice;
}