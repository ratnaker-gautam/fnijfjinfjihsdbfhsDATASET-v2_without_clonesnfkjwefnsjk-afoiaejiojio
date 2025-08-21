//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

typedef struct {
    time_t timestamp;
    enum { INFO, ERROR, WARNING } level;
    char module[50];
    int pid;
    char message[256];
} LogEntry;

void parse_log(FILE *fp, LogEntry *entry) {
    char buffer[256];
    fgets(buffer, sizeof(buffer), fp);

    sscanf(buffer, "[%d-%d-%d %d:%d:%d.%d] [%[^]] %c %s %d %s",
           &entry->timestamp, &entry->timestamp, &entry->timestamp,
           &entry->level, entry->module, &entry->pid, entry->message);

    entry->message[strcspn(entry->message, "\n")] = '\0';
}

void print_log(const LogEntry *entry) {
    char level_str[10];

    switch (entry->level) {
        case INFO: strcpy(level_str, "INFO"); break;
        case ERROR: strcpy(level_str, "ERROR"); break;
        case WARNING: strcpy(level_str, "WARNING"); break;
    }

    printf("[%s] [%s] [PID:%d] %s\n", ctime(&entry->timestamp), level_str, entry->pid, entry->message);
}

int main(int argc, char *argv[]) {
    FILE *fp;
    LogEntry entry;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    while (fread(&entry, sizeof(LogEntry), 1, fp) > 0) {
        parse_log(fp, &entry);
        print_log(&entry);
    }

    fclose(fp);

    return 0;
}