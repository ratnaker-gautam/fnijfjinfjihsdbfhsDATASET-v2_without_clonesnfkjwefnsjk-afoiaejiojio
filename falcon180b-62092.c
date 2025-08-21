//Falcon-180B DATASET v1.0 Category: Log analysis ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1000

typedef struct {
    char *ip;
    int count;
} IPCount;

void print_ip_counts(IPCount *ip_counts, int num_ips) {
    printf("IP Address\tCount\n");
    for (int i = 0; i < num_ips; i++) {
        printf("%s\t%d\n", ip_counts[i].ip, ip_counts[i].count);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *ip;
    IPCount ip_counts[1000];
    int num_ips = 0;

    file = fopen("logfile.txt", "r");

    if (file == NULL) {
        printf("Error opening file\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        ip = strstr(line, " - ");
        if (ip!= NULL) {
            ip += 3;
            int len = strlen(ip);
            if (len > 15) {
                ip[15] = '\0';
            }
            int i;
            for (i = 0; i < num_ips; i++) {
                if (strcmp(ip_counts[i].ip, ip) == 0) {
                    ip_counts[i].count++;
                    break;
                }
            }
            if (i == num_ips) {
                strcpy(ip_counts[num_ips].ip, ip);
                ip_counts[num_ips].count = 1;
                num_ips++;
            }
        }
    }

    fclose(file);

    print_ip_counts(ip_counts, num_ips);

    return 0;
}