//MISTRAL-7B DATASET v1.0 Category: Log analysis ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_IP_LENGTH 16
#define BUFFER_SIZE 1024

typedef struct {
    char ip[MAX_IP_LENGTH];
    int count;
} ip_stats;

bool is_valid_ip(const char *ip) {
    int octet[4];
    bool valid = true;

    sscanf(ip, "%d.%d.%d.%d", &octet[0], &octet[1], &octet[2], &octet[3]);

    for (int i = 0; i < 4; ++i) {
        if (octet[i] < 0 || octet[i] > 255) {
            valid = false;
            break;
        }
    }

    return valid;
}

int main() {
    FILE *file;
    char buffer[BUFFER_SIZE];
    char token[MAX_IP_LENGTH];
    ip_stats *ips = NULL;
    int num_ips = 0, index;

    file = fopen("mylog.log", "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    while (fgets(buffer, sizeof(buffer), file)) {
        char *ip_start = strchr(buffer, ' ');
        if (!ip_start) continue;

        strncpy(token, ip_start, sizeof(token));
        token[sizeof(token) - 1] = '\0';

        if (!is_valid_ip(token)) continue;

        // Resize ip_stats array if necessary
        if (num_ips == 0) {
            ips = malloc(sizeof(ip_stats));
            ips[0].count = 1;
            strcpy(ips[0].ip, token);
            num_ips = 1;
        } else {
            bool ip_found = false;

            for (int i = 0; i < num_ips; ++i) {
                if (strcmp(ips[i].ip, token) == 0) {
                    ++ips[i].count;
                    ip_found = true;
                    break;
                }
            }

            if (!ip_found) {
                ip_stats *new_ip = malloc(sizeof(ip_stats));
                strcpy(new_ip->ip, token);
                new_ip->count = 1;

                if (num_ips > 0) {
                    for (int i = num_ips - 1; i >= 0; --i) {
                        ++num_ips;
                        ip_stats *temp = ips + i;
                        ips = ips + num_ips;
                        *ips = *temp;
                    }
                    ips[num_ips - 1] = *new_ip;
                } else {
                    ips = malloc(sizeof(ip_stats) * (num_ips + 1));
                    ips[num_ips] = *new_ip;
                }
            }
        }
    }

    fclose(file);

    printf("\nIP Address\t\tCount\n------------------------\n");

    for (int i = 0; i < num_ips; ++i) {
        printf("%s\t%d\n", ips[i].ip, ips[i].count);
    }

    free(ips);

    return EXIT_SUCCESS;
}