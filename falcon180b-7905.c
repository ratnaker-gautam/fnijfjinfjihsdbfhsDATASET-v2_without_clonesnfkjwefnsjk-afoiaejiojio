//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024
#define MAX_WORD_SIZE 32
#define MAX_LOG_FILES 10

typedef struct {
    char name[MAX_LINE_SIZE];
    FILE *fp;
} log_file_t;

log_file_t log_files[MAX_LOG_FILES];
int num_log_files = 0;

void add_log_file(char *filename) {
    if (num_log_files >= MAX_LOG_FILES) {
        printf("Error: Too many log files!\n");
        return;
    }

    log_files[num_log_files].fp = fopen(filename, "r");
    if (log_files[num_log_files].fp == NULL) {
        printf("Error: Could not open log file '%s'\n", filename);
        return;
    }

    strcpy(log_files[num_log_files].name, filename);
    num_log_files++;
}

void search_log_files(char *keyword) {
    int i, j;
    char line[MAX_LINE_SIZE];
    char word[MAX_WORD_SIZE];

    for (i = 0; i < num_log_files; i++) {
        printf("Searching in log file '%s'...\n", log_files[i].name);

        while (fgets(line, MAX_LINE_SIZE, log_files[i].fp)!= NULL) {
            j = 0;
            while (isspace(line[j])) {
                j++;
            }

            if (line[j] == '#') {
                continue;
            }

            strcpy(word, &line[j]);
            j = strlen(word);

            while (isspace(line[j])) {
                j++;
            }

            if (line[j] == '\n') {
                line[j] = '\0';
            }

            if (strstr(word, keyword)!= NULL) {
                printf("Found in line: %s\n", line);
            }
        }

        fclose(log_files[i].fp);
    }
}

int main() {
    int i;

    add_log_file("logfile1.txt");
    add_log_file("logfile2.txt");
    add_log_file("logfile3.txt");

    search_log_files("ERROR");

    for (i = 0; i < num_log_files; i++) {
        fclose(log_files[i].fp);
    }

    return 0;
}