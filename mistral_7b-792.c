//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define NUM_COLS 6

struct log_entry {
    char username[32];
    char ip_address[20];
    int status;
    time_t login_time;
};

void parse_log_line(char *line, struct log_entry *entry) {
    char *token[NUM_COLS];
    int i;

    /* Tokenize the line */
    i = 0;
    token[i++] = strtok(line, ",\\s+");
    strcpy(entry->username, token[0]);
    token[i++] = strtok(NULL, ",\\s+");
    strcpy(entry->ip_address, token[0]);
    token[i++] = strtok(NULL, ",\\s+");
    entry->status = atoi(token[0]);
    token[i++] = strtok(NULL, ",\\s+");
    strptime(token[0], "%d/%b/%Y:%H:%M:%S %z", &entry->login_time);
}

void process_log_file(FILE *file, char *filter) {
    char line[MAX_LINE_LENGTH];
    struct log_entry entry;
    int num_entries = 0;
    int num_success = 0;
    int num_failure = 0;
    long total_time = 0;
    time_t start_time, end_time;

    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, filter) == NULL) {
            continue;
        }

        parse_log_line(line, &entry);

        if (entry.status == 200) {
            num_success++;
            total_time += (long)(entry.login_time - start_time);
        } else {
            num_failure++;
        }

        num_entries++;

        if (num_entries == 1) {
            start_time = entry.login_time;
        }
    }

    fclose(file);

    printf("Statistics for log file:\n");
    printf("--------------------------\n");
    printf("Number of successful logins: %d\n", num_success);
    printf("Number of failed logins: %d\n", num_failure);
    printf("Average login time: %.2f seconds\n", (float)total_time / num_success);
    printf("Longest login time: %s\n", ctime(&entry.login_time));
}

int main(int argc, char *argv[]) {
    FILE *file;
    char *filter = NULL;

    if (argc != 3) {
        printf("Usage: %s <logfile> <filter>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Error opening log file");
        return 1;
    }

    filter = argv[2];

    process_log_file(file, filter);

    fclose(file);

    return 0;
}