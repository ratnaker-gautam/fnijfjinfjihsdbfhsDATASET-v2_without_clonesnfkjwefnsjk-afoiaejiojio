//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

#define MAX_APS 20
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} WifiAP;

// Function to parse the output of the iwlist command
void parse_wifi_output(char *buffer, WifiAP *wifi_aps, int *count) {
    char *line = strtok(buffer, "\n");
    while (line != NULL) {
        if (strstr(line, "ESSID:")) {
            strcpy(wifi_aps[*count].ssid, line + 7);
            // Remove surrounding quotes
            char *end = strchr(wifi_aps[*count].ssid, '"');
            if (end) *end = '\0';
            char *start = strchr(wifi_aps[*count].ssid, '"');
            if (start) memmove(wifi_aps[*count].ssid, start + 1, strlen(start + 1) + 1);
        }
        if (strstr(line, "Signal level=")) {
            sscanf(line, " Signal level=%d", &wifi_aps[*count].signal_strength);
            (*count)++;
        }
        line = strtok(NULL, "\n");
    }
}

// Function to execute the iwlist command
void fetch_wifi_data(WifiAP *wifi_aps, int *count) {
    FILE *fp;
    char buffer[BUFFER_SIZE];

    // Using popen to execute iwlist
    fp = popen("sudo iwlist wlan0 scan", "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    // Read the output a line at a time - output it.
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        parse_wifi_output(buffer, wifi_aps, count);
    }

    // Close the process
    pclose(fp);
}

// Function to display the Wi-Fi access points and their signal strengths
void display_wifi_aps(WifiAP *wifi_aps, int count) {
    printf("\nList of Available Wi-Fi Access Points:\n");
    printf("--------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("SSID: %s | Signal Strength: %d dBm\n",
               wifi_aps[i].ssid, wifi_aps[i].signal_strength);
    }
    printf("--------------------------------------\n");
}

void handle_exit(int sig) {
    printf("\nExiting the Wi-Fi Signal Strength Analyzer. Peaceful departures...\n");
    exit(0);
}

int main() {
    signal(SIGINT, handle_exit);

    WifiAP wifi_aps[MAX_APS];
    int count = 0;

    while (1) {
        count = 0;
        fetch_wifi_data(wifi_aps, &count);
        display_wifi_aps(wifi_aps, count);
        printf("Refreshing data... Please wait...\n");
        sleep(10); // Wait for 10 seconds before refreshing data
    }

    return 0;
}