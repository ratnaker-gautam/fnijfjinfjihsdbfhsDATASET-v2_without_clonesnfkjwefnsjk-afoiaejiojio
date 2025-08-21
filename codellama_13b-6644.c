//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: Ken Thompson
/*
 * Ken Thompson's Log Analysis Program
 *
 * Written by: Ken Thompson
 * Date: 1974
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LINE_LEN 1024
#define MAX_FILE_LEN 1024

struct log_entry {
    time_t time;
    char host[128];
    char path[128];
    int status;
    int bytes;
};

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LEN];
    char *token;
    struct log_entry entry;
    while (fgets(line, MAX_LINE_LEN, log_file)) {
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        entry.time = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(entry.host, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        strcpy(entry.path, token);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        entry.status = strtol(token, NULL, 10);
        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        entry.bytes = strtol(token, NULL, 10);

        printf("Time: %s\n", ctime(&entry.time));
        printf("Host: %s\n", entry.host);
        printf("Path: %s\n", entry.path);
        printf("Status: %d\n", entry.status);
        printf("Bytes: %d\n", entry.bytes);
        printf("\n");
    }

    fclose(log_file);
    return 0;
}