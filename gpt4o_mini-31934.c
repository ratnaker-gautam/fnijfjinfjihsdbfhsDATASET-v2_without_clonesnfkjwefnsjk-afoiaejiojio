//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>

#define MAX_AP 50
#define SSID_LEN 32
#define MAX_LINE_LEN 256

typedef struct {
    char ssid[SSID_LEN];
    int signal_strength;
} AccessPoint;

AccessPoint access_points[MAX_AP];
int ap_count = 0;

// Function to handle SIGINT signal and gracefully exit the program
void handle_sigint(int sig) {
    printf("\nExiting Wi-Fi Signal Strength Analyzer...\n");
    exit(0);
}

// Function to parse the output of the command 'nmcli -t -f SSID,SIGNAL dev wifi'
void parse_wifi_info() {
    FILE *fp;
    char buffer[MAX_LINE_LEN];
    char command[] = "nmcli -t -f SSID,SIGNAL dev wifi";

    if ((fp = popen(command, "r")) == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    while (fgets(buffer, sizeof(buffer) - 1, fp) != NULL && ap_count < MAX_AP) {
        char *ssid = strtok(buffer, ":");
        char *signal = strtok(NULL, ":");

        if (ssid && signal) {
            strncpy(access_points[ap_count].ssid, ssid, SSID_LEN);
            access_points[ap_count].signal_strength = atoi(signal);
            ap_count++;
        }
    }

    pclose(fp);
}

// Function to display the access points and their signal strengths
void display_ap_info() {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("---------------------------\n");
    printf("%-32s %-15s\n", "SSID", "Signal Strength (dBm)");
    printf("---------------------------\n");

    for (int i = 0; i < ap_count; i++) {
        printf("%-32s %-15d\n", access_points[i].ssid, access_points[i].signal_strength);
    }

    printf("---------------------------\n");
}

// Function to find the strongest Wi-Fi signal
void find_strongest_signal() {
    if (ap_count == 0) {
        printf("No Wi-Fi networks found.\n");
        return;
    }

    AccessPoint strongest_ap = access_points[0];
    for (int i = 1; i < ap_count; i++) {
        if (access_points[i].signal_strength > strongest_ap.signal_strength) {
            strongest_ap = access_points[i];
        }
    }

    printf("Strongest Wi-Fi Signal:\n");
    printf("SSID: %-32s Signal Strength: %-15d dBm\n", strongest_ap.ssid, strongest_ap.signal_strength);
}

int main() {
    signal(SIGINT, handle_sigint);

    while (1) {
        // Clear previous access points data
        ap_count = 0;
        memset(access_points, 0, sizeof(access_points));

        // Parse and display the Wi-Fi info
        parse_wifi_info();
        display_ap_info();
        find_strongest_signal();

        printf("\nRefreshing in 10 seconds...\n");
        sleep(10);
    }

    return 0;
}