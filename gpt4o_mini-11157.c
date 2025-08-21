//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_APS 30
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[32];
    int signal_strength;
    int frequency;
} AccessPoint;

void fetch_access_points(AccessPoint *aps, int *count);
void display_signal_strength(AccessPoint *aps, int count);
void handle_signal(int signal);

int main() {
    int count = 0;
    AccessPoint aps[MAX_APS];

    signal(SIGINT, handle_signal); // Catch Ctrl+C to exit gracefully

    while (1) {
        fetch_access_points(aps, &count);
        display_signal_strength(aps, count);
        sleep(5); // Fetch every 5 seconds
    }

    return 0;
}

void fetch_access_points(AccessPoint *aps, int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];
    char command[] = "nmcli -t -f SSID,SIGNAL,FREQ dev wifi list";

    *count = 0; // Reset count

    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL) {
        if (*count >= MAX_APS) {
            break; // Avoid overflow
        }
        
        // Parse the output into AccessPoint structure
        sscanf(buffer, "%31[^:]:%d:%d", aps[*count].ssid, &aps[*count].signal_strength, &aps[*count].frequency);
        (*count)++;
    }

    pclose(fp);
}

void display_signal_strength(AccessPoint *aps, int count) {
    printf("\n\nWi-Fi Signal Strength Analyzer\n");
    printf("====================================\n");
    printf("%-32s %-15s %-10s\n", "SSID", "Signal Strength", "Frequency");
    printf("====================================\n");

    for (int i = 0; i < count; i++) {
        printf("%-32s %-15d %-10d\n", aps[i].ssid, aps[i].signal_strength, aps[i].frequency);
    }

    printf("====================================\n");
}

void handle_signal(int signal) {
    if (signal == SIGINT) {
        printf("\nExiting Wi-Fi Signal Strength Analyzer...\n");
        exit(0);
    }
}