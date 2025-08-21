//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>
#include <sys/stat.h>
#include <time.h>

typedef struct {
    char filename[100];
    unsigned long long bytes;
    int accesses;
} FileStats;

typedef struct {
    char method[10];
    char path[100];
    char status[5];
    char user[20];
    char time[20];
} LogEntry;

FileStats files[100];
int num_files = 0;

LogEntry logs[10000];
int num_logs = 0;

void init_files() {
    for (int i = 0; i < 100; i++) {
        strcpy(files[i].filename, "file");
        files[i].bytes = 0;
        files[i].accesses = 0;
    }
}

void parse_log(char *line) {
    LogEntry entry;
    sscanf(line, "%s %s %s %s %s", entry.method, entry.path, entry.status, entry.user, entry.time);

    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].filename, basename(entry.path)) == 0) {
            files[i].accesses++;
            files[i].bytes += strlen(line) + 1;
            break;
        }
    }

    strcpy(files[num_files].filename, basename(entry.path));
    files[num_files].bytes = strlen(line) + 1;
    files[num_files].accesses = 1;
    num_files++;

    strcpy(logs[num_logs].method, entry.method);
    strcpy(logs[num_logs].path, entry.path);
    strcpy(logs[num_logs].status, entry.status);
    strcpy(logs[num_logs].user, entry.user);
    strcpy(logs[num_logs].time, entry.time);
    num_logs++;
}

void read_log(char *filename) {
    FILE *file = fopen(filename, "r");
    char line[1024];

    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return;
    }

    while (fgets(line, sizeof(line), file) != NULL) {
        parse_log(line);
    }

    fclose(file);
}

void print_stats() {
    printf("-----------------------------------------\n");
    printf("| File       | Bytes | Accesses |\n");
    printf("-----------------------------------------\n");

    for (int i = 0; i < num_files; i++) {
        printf("| %-10s | %-10llu | %-10d |\n", files[i].filename, files[i].bytes, files[i].accesses);
    }

    printf("-----------------------------------------\n");
}

int main() {
    init_files();

    read_log("log1.txt");
    read_log("log2.txt");
    read_log("log3.txt");

    print_stats();

    return 0;
}