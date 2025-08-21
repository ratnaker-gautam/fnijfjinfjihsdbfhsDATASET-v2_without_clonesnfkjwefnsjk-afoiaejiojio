//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_IPS 100
#define MAX_LOG_LEVEL 50

typedef struct {
    char ip[16];
    int warning_count;
    int error_count;
    int info_count;
} LogSummary;

void to_lower(char* str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower((unsigned char)str[i]);
    }
}

void add_ip(LogSummary* summaries, int* ip_count, const char* ip) {
    for (int i = 0; i < *ip_count; i++) {
        if (strcmp(summaries[i].ip, ip) == 0) {
            return;
        }
    }
    strcpy(summaries[*ip_count].ip, ip);
    summaries[*ip_count].warning_count = 0;
    summaries[*ip_count].error_count = 0;
    summaries[*ip_count].info_count = 0;
    (*ip_count)++;
}

void analyze_log(const char* filename) {
    FILE* file = fopen(filename, "r");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    LogSummary summaries[MAX_IPS] = {0};
    int ip_count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file)) {
        char* token = strtok(line, " ");
        char* ip = strtok(NULL, " ");  // Assuming IP is the second token
        char* log_level = strtok(NULL, " ");  // Assuming severity is the third token

        if (ip != NULL && log_level != NULL) {
            add_ip(summaries, &ip_count, ip);

            for (int i = 0; i < ip_count; i++) {
                if (strcmp(summaries[i].ip, ip) == 0) {
                    to_lower(log_level);
                    if (strstr(log_level, "error") != NULL) {
                        summaries[i].error_count++;
                    } else if (strstr(log_level, "warning") != NULL) {
                        summaries[i].warning_count++;
                    } else if (strstr(log_level, "info") != NULL) {
                        summaries[i].info_count++;
                    }
                }
            }
        }
    }

    fclose(file);

    printf("Log Summary Report:\n");
    printf("%-15s %-10s %-10s %-10s\n", "IP Address", "INFO", "WARNING", "ERROR");
    for (int i = 0; i < ip_count; i++) {
        printf("%-15s %-10d %-10d %-10d\n", summaries[i].ip,
               summaries[i].info_count,
               summaries[i].warning_count,
               summaries[i].error_count);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }
    
    analyze_log(argv[1]);

    return EXIT_SUCCESS;
}