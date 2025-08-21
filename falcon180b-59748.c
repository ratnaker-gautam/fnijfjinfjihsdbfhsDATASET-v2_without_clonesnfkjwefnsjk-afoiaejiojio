//Falcon-180B DATASET v1.0 Category: Intrusion detection system ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <dirent.h>
#include <sys/stat.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_ENTRY_LENGTH 1024

typedef struct log_entry {
    time_t timestamp;
    char message[MAX_LOG_ENTRY_LENGTH];
} LogEntry;

LogEntry log[MAX_LOG_ENTRIES];
int num_entries = 0;

void add_log_entry(const char* message) {
    time_t now = time(NULL);
    strncpy(log[num_entries].message, message, MAX_LOG_ENTRY_LENGTH - 1);
    log[num_entries].message[MAX_LOG_ENTRY_LENGTH - 1] = '\0';
    log[num_entries].timestamp = now;
    num_entries++;
    if (num_entries >= MAX_LOG_ENTRIES) {
        num_entries = 0;
    }
}

void print_log() {
    for (int i = 0; i < num_entries; i++) {
        printf("%.24s - %s\n", ctime(&log[i].timestamp), log[i].message);
    }
}

void monitor_file(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        return;
    }

    char line[MAX_LOG_ENTRY_LENGTH];
    while (fgets(line, MAX_LOG_ENTRY_LENGTH, file)!= NULL) {
        add_log_entry(line);
    }

    fclose(file);
}

void monitor_directory(const char* directory) {
    DIR* dir = opendir(directory);
    if (dir == NULL) {
        printf("Error: could not open directory '%s'\n", directory);
        return;
    }

    struct dirent* entry;
    while ((entry = readdir(dir))!= NULL) {
        if (entry->d_type == DT_REG) {
            char path[MAX_LOG_ENTRY_LENGTH];
            snprintf(path, MAX_LOG_ENTRY_LENGTH, "%s/%s", directory, entry->d_name);
            monitor_file(path);
        }
    }

    closedir(dir);
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <file or directory>\n", argv[0]);
        return 1;
    }

    char* target = argv[1];
    struct stat st;
    if (stat(target, &st) == 0) {
        if (S_ISDIR(st.st_mode)) {
            monitor_directory(target);
        } else {
            monitor_file(target);
        }
    } else {
        printf("Error: '%s' is not a valid file or directory\n", target);
    }

    return 0;
}