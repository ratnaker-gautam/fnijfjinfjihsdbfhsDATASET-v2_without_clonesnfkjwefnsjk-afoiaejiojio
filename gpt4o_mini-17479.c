//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_AP 100
#define MAX_SSID_LEN 32
#define MAX_SIGNAL_LEN 20
#define COMMAND_BUFFER 128

typedef struct {
    char ssid[MAX_SSID_LEN];
    char signalStrength[MAX_SIGNAL_LEN];
} AccessPoint;

void get_signal_strength(AccessPoint ap[], int *count) {
    FILE *fp;
    char command[COMMAND_BUFFER] = "sudo iwlist scan 2>/dev/null | grep -E 'ESSID|Signal|Quality'";
    char buffer[COMMAND_BUFFER];
    int apIndex = 0;
    char ssid[MAX_SSID_LEN];

    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "ESSID:")) {
            sscanf(buffer, " ESSID:\"%[^\"]\"", ssid);
            if (ssid[0] != '\0') {
                strcpy(ap[apIndex].ssid, ssid);
            }
        } else if (strstr(buffer, "Signal level=")) {
            sscanf(buffer, " Signal level=%[^\n]", ap[apIndex].signalStrength);
            apIndex++;
        }
    }

    *count = apIndex;
    pclose(fp);
}

void display_signal_strength(AccessPoint ap[], int count) {
    printf("\nWi-Fi Access Points and Signal Strength:\n");
    printf("------------------------------------------------\n");
    printf("%-30s %-15s\n", "SSID", "Signal Strength");
    printf("------------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-30s %-15s\n", ap[i].ssid, ap[i].signalStrength);
    }

    printf("------------------------------------------------\n");
}

void sort_by_signal_strength(AccessPoint ap[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            int signalA = atoi(ap[i].signalStrength);
            int signalB = atoi(ap[j].signalStrength);
            if (signalA < signalB) {
                AccessPoint temp = ap[i];
                ap[i] = ap[j];
                ap[j] = temp;
            }
        }
    }
}

int main() {
    AccessPoint ap[MAX_AP];
    int count;

    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("================================\n");

    get_signal_strength(ap, &count);
    
    if (count == 0) {
        printf("No access points found.\n");
        return EXIT_FAILURE;
    }

    sort_by_signal_strength(ap, count);
    display_signal_strength(ap, count);

    return EXIT_SUCCESS;
}