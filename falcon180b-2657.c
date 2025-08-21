//Falcon-180B DATASET v1.0 Category: File handling ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1000

typedef struct {
    char *filename;
    FILE *fp;
} File;

int create_file(char *filename) {
    File *f = malloc(sizeof(File));
    if (f == NULL) {
        printf("Error: Memory allocation failed\n");
        return -1;
    }

    f->filename = strdup(filename);
    if (f->filename == NULL) {
        printf("Error: Memory allocation failed\n");
        free(f);
        return -1;
    }

    f->fp = fopen(filename, "w");
    if (f->fp == NULL) {
        printf("Error: Could not create file '%s'\n", filename);
        free(f->filename);
        free(f);
        return -1;
    }

    return 0;
}

int write_line(File *f, char *line) {
    if (fwrite(line, strlen(line), 1, f->fp)!= 1) {
        printf("Error: Could not write line to file '%s'\n", f->filename);
        return -1;
    }

    return 0;
}

int read_line(File *f, char *line) {
    if (fgets(line, MAX_LINE_SIZE, f->fp) == NULL) {
        printf("Error: Could not read line from file '%s'\n", f->filename);
        return -1;
    }

    return 0;
}

int close_file(File *f) {
    if (fclose(f->fp)!= 0) {
        printf("Error: Could not close file '%s'\n", f->filename);
        return -1;
    }

    free(f->filename);
    free(f);

    return 0;
}

int main() {
    char filename[100] = "funny_example.txt";
    char line[MAX_LINE_SIZE];

    File *f = NULL;
    int ret = create_file(filename);
    if (ret!= 0) {
        return ret;
    }

    printf("Enter some funny lines:\n");
    while (fgets(line, MAX_LINE_SIZE, stdin)!= NULL) {
        ret = write_line(f, line);
        if (ret!= 0) {
            break;
        }
    }

    printf("Reading file:\n");
    fseek(f->fp, 0, SEEK_SET);
    while (read_line(f, line) == 0) {
        printf("%s", line);
    }

    ret = close_file(f);
    if (ret!= 0) {
        return ret;
    }

    return 0;
}