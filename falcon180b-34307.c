//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1000
#define MAX_WORD_SIZE 50

struct log_entry {
    char ip[MAX_WORD_SIZE];
    char request[MAX_WORD_SIZE];
    int status_code;
};

int main() {
    FILE *log_file;
    char log_data[MAX_LOG_SIZE];
    int num_entries = 0;
    struct log_entry entries[MAX_LOG_SIZE];

    log_file = fopen("logfile.txt", "r");
    if (log_file == NULL) {
        printf("Error: could not open log file.\n");
        return 1;
    }

    while (fgets(log_data, MAX_LOG_SIZE, log_file)!= NULL) {
        char *token = strtok(log_data, " ");
        if (token == NULL) {
            continue;
        }

        int i = 0;
        while (i < MAX_WORD_SIZE && token[i]!= '\0') {
            entries[num_entries].ip[i] = token[i];
            i++;
        }
        entries[num_entries].ip[i] = '\0';

        token = strtok(NULL, " ");
        if (token == NULL) {
            continue;
        }

        i = 0;
        while (i < MAX_WORD_SIZE && token[i]!= '\0') {
            entries[num_entries].request[i] = token[i];
            i++;
        }
        entries[num_entries].request[i] = '\0';

        entries[num_entries].status_code = atoi(token);
        num_entries++;
    }

    fclose(log_file);

    printf("IP Address\tRequest\tStatus Code\n");
    for (int i = 0; i < num_entries; i++) {
        printf("%s\t%s\t%d\n", entries[i].ip, entries[i].request, entries[i].status_code);
    }

    return 0;
}