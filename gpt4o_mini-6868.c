//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_WIFI_NETWORKS 100
#define COMMAND_LENGTH 100

typedef struct {
    char ssid[32];
    char quality[10];
    char frequency[10];
} WifiNetwork;

void printResults(WifiNetwork networks[], int count) {
    printf("\n📡 Wi-Fi Networks Found: %d \n", count);
    printf("---------------------------------------------\n");
    printf("| %s\t\t | %s\t | %s\t |\n", "SSID", "Quality", "Frequency");
    printf("---------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("| %-25s | %-8s | %-10s |\n", networks[i].ssid, networks[i].quality, networks[i].frequency);
    }
    printf("---------------------------------------------\n");
}

int executeCommand(char *command, char *output) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening pipe!\n");
        return -1;
    }

    fread(output, sizeof(char), COMMAND_LENGTH, fp);
    pclose(fp);
    return 0;
}

int parseOutput(char *output, WifiNetwork networks[]) {
    char *line = strtok(output, "\n");
    int count = 0;

    while (line != NULL && count < MAX_WIFI_NETWORKS) {
        if (strstr(line, "ESSID") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[count].ssid);
        } else if (strstr(line, "Quality") != NULL) {
            sscanf(line, " Quality=%[^ ]", networks[count].quality);
        } else if (strstr(line, "Frequency") != NULL) {
            sscanf(line, " Frequency:%s", networks[count].frequency);
            count++;
        }
        line = strtok(NULL, "\n");
    }
    return count;
}

int main() {
    WifiNetwork networks[MAX_WIFI_NETWORKS];
    char output[COMMAND_LENGTH];
    char command[COMMAND_LENGTH] = "iwlist wlan0 scan 2>/dev/null";

    printf("🚀 Starting Wi-Fi Network Scanner... Hold tight!\n");

    // Execute the command to get the wireless networks
    if (executeCommand(command, output) == -1) {
        fprintf(stderr, "Failed to execute command.\n");
        return EXIT_FAILURE;
    }

    // Parse the output into networks array
    int count = parseOutput(output, networks);

    // Print out the results
    printResults(networks, count);

    return EXIT_SUCCESS;
}