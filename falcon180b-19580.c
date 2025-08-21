//Falcon-180B DATASET v1.0 Category: Antivirus scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILE_SIZE (1024 * 1024)
#define MAX_LINE_SIZE 1024

struct file_info {
    char *filename;
    FILE *fp;
    size_t filesize;
};

void read_file(struct file_info *file) {
    char line[MAX_LINE_SIZE];
    size_t linesize = 0;
    while (fgets(line, MAX_LINE_SIZE, file->fp)!= NULL) {
        linesize += strlen(line);
        if (linesize >= MAX_FILE_SIZE) {
            break;
        }
    }
    file->filesize = linesize;
}

int is_infected(char *line) {
    if (strstr(line, "virus")!= NULL) {
        return 1;
    }
    if (strstr(line, "malware")!= NULL) {
        return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    struct file_info file;
    file.filename = argv[1];
    file.fp = fopen(file.filename, "r");
    if (file.fp == NULL) {
        printf("Error opening file: %s\n", file.filename);
        exit(1);
    }

    read_file(&file);

    char line[MAX_LINE_SIZE];
    size_t linesize = 0;
    int num_infected = 0;

    while (fgets(line, MAX_LINE_SIZE, file.fp)!= NULL) {
        linesize += strlen(line);
        if (linesize >= MAX_FILE_SIZE) {
            break;
        }
        if (is_infected(line)) {
            num_infected++;
        }
    }

    fclose(file.fp);

    if (num_infected > 0) {
        printf("File is infected with %d viruses.\n", num_infected);
    } else {
        printf("File is clean.\n");
    }

    exit(0);
}