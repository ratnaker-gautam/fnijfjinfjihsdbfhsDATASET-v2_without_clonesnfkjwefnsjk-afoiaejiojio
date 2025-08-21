//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define SSID_MAX_LEN 32
#define SIGNAL_MAX_LEN 8

typedef struct {
    char ssid[SSID_MAX_LEN];
    int signal_strength;
} WiFiNetwork;

void parse_signal_strength(const char *line, WiFiNetwork *network) {
    if (sscanf(line, "%31s %7d", network->ssid, &network->signal_strength) != 2) {
        fprintf(stderr, "Failed to parse line: %s\n", line);
    }
}

void execute_command(const char *command, FILE **fp) {
    *fp = popen(command, "r");
    if (*fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }
}

void analyze_wifi_signals() {
    FILE *fp = NULL;
    char buffer[BUFFER_SIZE];
    WiFiNetwork networks[100];
    int network_count = 0;

    const char *command = "nmcli -t -f SSID,SIGNAL dev wifi";
    execute_command(command, &fp);

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (network_count >= 100) {
            fprintf(stderr, "Maximum network limit reached!\n");
            break;
        }
        parse_signal_strength(buffer, &networks[network_count]);
        network_count++;
    }

    if (pclose(fp) == -1) {
        perror("Failed to close command stream");
        exit(EXIT_FAILURE);
    }

    printf("\n--- Wi-Fi Signal Strength Analyzer ---\n");
    printf("%-32s %-10s\n", "SSID", "Signal (dBm)");
    printf("---------------------------------------\n");

    for (int i = 0; i < network_count; i++) {
        printf("%-32s %-10d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

void print_signal_quality(int signal_strength) {
    if (signal_strength >= -50) {
        printf("Excellent signal quality\n");
    } else if (signal_strength >= -60) {
        printf("Good signal quality\n");
    } else if (signal_strength >= -70) {
        printf("Fair signal quality\n");
    } else {
        printf("Poor signal quality\n");
    }
}

void detailed_analysis() {
    char input[SSID_MAX_LEN];
    printf("\nEnter SSID to analyze its signal quality: ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = '\0'; // Remove newline character

    int strength;
    printf("Enter the signal strength found for '%s': ", input);
    scanf("%d", &strength);

    printf("\n--- Signal Quality Analysis ---\n");
    printf("SSID: %s\n", input);
    printf("Signal strength: %d dBm\n", strength);
    print_signal_quality(strength);
}

int main(int argc, char *argv[]) {
    printf("Starting Wi-Fi Signal Strength Analyzer...\n");

    analyze_wifi_signals();
    detailed_analysis();

    printf("\nThank you for using the Wi-Fi Signal Strength Analyzer!\n");
    return 0;
}