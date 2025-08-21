//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_IPS 1000
#define IP_ADDRESS_LENGTH 16

typedef struct {
    char ip[IP_ADDRESS_LENGTH];
    int count;
} IpCount;

void initialize_ip_counts(IpCount ips[], int *n) {
    *n = 0;
    for (int i = 0; i < MAX_IPS; i++) {
        ips[i].count = 0;
    }
}

int find_ip(IpCount ips[], int n, const char *ip) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ips[i].ip, ip) == 0) {
            return i;
        }
    }
    return -1;
}

void sort_ips(IpCount ips[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (ips[i].count < ips[j].count) {
                IpCount temp = ips[i];
                ips[i] = ips[j];
                ips[j] = temp;
            }
        }
    }
}

void print_ip_counts(IpCount ips[], int n) {
    printf("\nIP Address Analysis:\n");
    printf("%-15s %s\n", "IP Address", "Request Count");
    for (int i = 0; i < n; i++) {
        printf("%-15s %d\n", ips[i].ip, ips[i].count);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        perror("Could not open log file");
        return EXIT_FAILURE;
    }

    IpCount ip_counts[MAX_IPS];
    int unique_ips_count;
    initialize_ip_counts(ip_counts, &unique_ips_count);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), log_file) != NULL) {
        char ip[IP_ADDRESS_LENGTH];
        if (sscanf(line, "%s", ip) == 1) {
            int index = find_ip(ip_counts, unique_ips_count, ip);
            if (index == -1) { // New IP
                if (unique_ips_count < MAX_IPS) {
                    strcpy(ip_counts[unique_ips_count].ip, ip);
                    ip_counts[unique_ips_count].count = 1;
                    unique_ips_count++;
                }
            } else { // Existing IP
                ip_counts[index].count++;
            }
        }
    }

    fclose(log_file);
    
    sort_ips(ip_counts, unique_ips_count);
    print_ip_counts(ip_counts, unique_ips_count);

    return EXIT_SUCCESS;
}