//Falcon-180B DATASET v1.0 Category: File handling ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *filename;
    FILE *file;
} File;

int main(int argc, char **argv) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    char *filename = argv[1];
    File file = {.filename = filename,.file = NULL };

    if (file_open(&file)) {
        printf("Error opening file '%s'\n", filename);
        exit(1);
    }

    char line[MAX_LINE_LENGTH] = { 0 };
    while (fgets(line, MAX_LINE_LENGTH, file.file)!= NULL) {
        int len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[--len] = '\0';
        }

        if (len == 0) {
            continue;
        }

        char *word = strtok(line, " ");
        while (word!= NULL) {
            printf("%s ", word);
            word = strtok(NULL, " ");
        }
        printf("\n");
    }

    file_close(&file);
    return 0;
}

int file_open(File *file) {
    file->file = fopen(file->filename, "r");
    if (file->file == NULL) {
        printf("Error opening file '%s'\n", file->filename);
        return 1;
    }
    return 0;
}

void file_close(File *file) {
    if (file->file!= NULL) {
        fclose(file->file);
        file->file = NULL;
    }
}