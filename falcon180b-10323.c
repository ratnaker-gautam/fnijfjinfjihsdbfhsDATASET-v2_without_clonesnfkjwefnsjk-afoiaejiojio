//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    FILE *file;
    int linenumber;
    char line[MAX_LINE_LENGTH];
} csv_file_t;

int csv_init(csv_file_t *file) {
    file->filename = NULL;
    file->file = NULL;
    file->linenumber = 0;
    file->line[0] = '\0';
    return 0;
}

int csv_open(csv_file_t *file, const char *filename) {
    file->filename = strdup(filename);
    file->file = fopen(filename, "r");
    if (file->file == NULL) {
        fprintf(stderr, "Error: %s\n", strerror(errno));
        return -1;
    }
    return 0;
}

int csv_close(csv_file_t *file) {
    if (file->file!= NULL) {
        fclose(file->file);
        free(file->filename);
        file->filename = NULL;
        file->file = NULL;
    }
    return 0;
}

char *csv_gets(csv_file_t *file) {
    if (file->linenumber == 0) {
        char *ptr = strchr(file->line, '\n');
        if (ptr!= NULL) {
            *ptr = '\0';
            file->linenumber++;
        }
    }
    char *result = strdup(file->line);
    memset(file->line, 0, MAX_LINE_LENGTH);
    file->linenumber = 0;
    return result;
}

int csv_eof(csv_file_t *file) {
    return feof(file->file);
}

int csv_error(csv_file_t *file) {
    return ferror(file->file);
}

int main() {
    csv_file_t file;
    csv_init(&file);
    csv_open(&file, "data.csv");

    char *line;
    while ((line = csv_gets(&file))!= NULL) {
        printf("%s", line);
        free(line);
    }

    csv_close(&file);
    return 0;
}