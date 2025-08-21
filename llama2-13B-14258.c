//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: retro
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_LINE_LENGTH 1024
#define MAX_LOG_SIZE 100000

struct log_entry {
    char time_str[20];
    char client_ip[16];
    char request_method[16];
    char request_uri[64];
    int response_code;
};

int main(void) {
    int i, j, k;
    char line[MAX_LINE_LENGTH];
    char log_file[] = "log.txt";
    FILE *fp;
    struct log_entry entries[100];
    int num_entries = 0;

    // Open the log file
    if ((fp = fopen(log_file, "r")) == NULL) {
        perror("Error opening log file");
        return 1;
    }

    // Read the log file and store the entries in an array
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        if (sscanf(line, "%d %[^ ] %[^ ] %d", &entries[num_entries].response_code,
                                            entries[num_entries].time_str,
                                            entries[num_entries].client_ip,
                                            entries[num_entries].request_method,
                                            entries[num_entries].request_uri) == 4) {
            num_entries++;
            if (num_entries == sizeof(entries) / sizeof(entries[0])) {
                break;
            }
        }
    }

    // Print out some fun statistics about the log file
    printf("Log File Statistics:\n");
    printf("-------------------------\n");
    printf("Total number of entries: %d\n", num_entries);
    printf("Longest request method: %s (%d entries)\n",
                                            entries[0].request_method,
                                            count_occurrences(entries, sizeof(entries[0].request_method),
                                                                                    "GET"));
    printf("Shortest request method: %s (%d entries)\n",
                                            entries[0].request_method,
                                            count_occurrences(entries, sizeof(entries[0].request_method),
                                                                                    "POST"));
    printf("Most common request URI: %s (%d entries)\n",
                                            entries[0].request_uri,
                                            count_occurrences(entries, sizeof(entries[0].request_uri),
                                                                                    "/index.html"));
    printf("Least common request URI: %s (%d entries)\n",
                                            entries[0].request_uri,
                                            count_occurrences(entries, sizeof(entries[0].request_uri),
                                                                                    "/about.html"));
    printf("Average response code: %d\n",
                                            average(entries, num_entries, sizeof(entries[0].response_code)));
    printf("Standard deviation of response code: %d\n",
                                            stdev(entries, num_entries, sizeof(entries[0].response_code)));

    // Print out the log entries in a fun format
    for (i = 0; i < num_entries; i++) {
        printf("[%s] %s %s %s %d\n",
                                            entries[i].time_str,
                                            entries[i].client_ip,
                                            entries[i].request_method,
                                            entries[i].request_uri,
                                            entries[i].response_code);
    }

    // Close the log file
    fclose(fp);

    return 0;
}

// Helper functions
int count_occurrences(struct log_entry entries[], int num_entries, const char *str) {
    int count = 0;
    for (int i = 0; i < num_entries; i++) {
        if (strcmp(entries[i].request_method, str) == 0) {
            count++;
        }
    }
    return count;
}

int average(struct log_entry entries[], int num_entries, int size) {
    int sum = 0;
    for (int i = 0; i < num_entries; i++) {
        sum += entries[i].response_code;
    }
    return sum / num_entries;
}

int stdev(struct log_entry entries[], int num_entries, int size) {
    int sum = 0;
    int square_sum = 0;
    for (int i = 0; i < num_entries; i++) {
        sum += entries[i].response_code;
        square_sum += (entries[i].response_code * entries[i].response_code);
    }
    return sqrt(square_sum / num_entries);
}