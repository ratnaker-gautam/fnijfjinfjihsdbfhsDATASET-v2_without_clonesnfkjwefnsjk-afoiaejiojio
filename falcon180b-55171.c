//Falcon-180B DATASET v1.0 Category: System event logger ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <sys/stat.h>

#define MAX_LOGS 1000
#define LOG_FILE "event.log"

struct log_entry {
    char message[256];
    time_t timestamp;
};

int main() {
    FILE *log_file;
    struct log_entry log_entries[MAX_LOGS];
    int num_entries = 0;
    int i;

    log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        printf("Error opening log file.\n");
        return 1;
    }

    // Read existing log entries
    struct stat file_stat;
    fstat(fileno(log_file), &file_stat);
    long file_size = file_stat.st_size;
    if (file_size > 0) {
        fseek(log_file, -sizeof(struct log_entry), SEEK_END);
        while (num_entries < MAX_LOGS && ftell(log_file) > 0) {
            fread(&log_entries[num_entries], sizeof(struct log_entry), 1, log_file);
            num_entries++;
        }
        fseek(log_file, 0, SEEK_END);
    }

    while (1) {
        printf("Enter a message to log (or type 'quit' to exit):\n");
        fgets(log_entries[num_entries].message, sizeof(log_entries[num_entries].message), stdin);

        if (strcmp(log_entries[num_entries].message, "quit") == 0) {
            break;
        }

        time(&log_entries[num_entries].timestamp);
        fprintf(log_file, "%s\n", log_entries[num_entries].message);
        num_entries++;

        if (num_entries >= MAX_LOGS) {
            num_entries = 0;
        }
    }

    fclose(log_file);
    return 0;
}