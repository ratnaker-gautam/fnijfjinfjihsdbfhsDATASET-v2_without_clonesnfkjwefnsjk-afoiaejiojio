//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_LOG_FILES 100

typedef struct {
    FILE *fp;
    char filename[MAX_LINE_SIZE];
} LOG_FILE;

typedef struct {
    int num_files;
    LOG_FILE log_files[MAX_LOG_FILES];
} LOG_ANALYZER;

void init_log_analyzer(LOG_ANALYZER *la) {
    la->num_files = 0;
}

int add_log_file(LOG_ANALYZER *la, char *filename) {
    if (la->num_files >= MAX_LOG_FILES) {
        return -1;
    }

    strncpy(la->log_files[la->num_files].filename, filename, MAX_LINE_SIZE);
    la->log_files[la->num_files].fp = fopen(filename, "r");

    if (la->log_files[la->num_files].fp == NULL) {
        return -1;
    }

    la->num_files++;

    return 0;
}

int analyze_logs(LOG_ANALYZER *la) {
    char line[MAX_LINE_SIZE];
    time_t start_time, end_time;
    int total_lines = 0;

    for (int i = 0; i < la->num_files; i++) {
        rewind(la->log_files[i].fp);
        start_time = time(NULL);

        while (fgets(line, MAX_LINE_SIZE, la->log_files[i].fp)!= NULL) {
            total_lines++;
        }

        end_time = time(NULL);

        printf("Log file %s has %d lines and took %ld seconds to analyze.\n",
               la->log_files[i].filename, total_lines, end_time - start_time);
    }

    return 0;
}

int main() {
    LOG_ANALYZER la;
    init_log_analyzer(&la);

    if (add_log_file(&la, "log1.txt") == -1) {
        printf("Error adding log file.\n");
        return -1;
    }

    if (add_log_file(&la, "log2.txt") == -1) {
        printf("Error adding log file.\n");
        return -1;
    }

    analyze_logs(&la);

    return 0;
}