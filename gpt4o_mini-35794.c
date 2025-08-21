//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 256

typedef struct {
    char ssid[BUFFER_SIZE];
    int signal_strength;
} NetworkInfo;

// Function to execute system command and capture output
void execute_command(const char *command, char *output, size_t output_size) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(EXIT_FAILURE);
    }
    if (fgets(output, output_size, fp) != NULL) {
        // Remove trailing newline character
        output[strcspn(output, "\n")] = '\0';
    }
    pclose(fp);
}

// Function to parse networks and their signal strength from the output of nmcli
int parse_networks(NetworkInfo *networks) {
    char command[] = "nmcli -t -f SSID,SIGNAL dev wifi";
    char output[BUFFER_SIZE];
    int count = 0;

    execute_command(command, output, sizeof(output));

    char *line = strtok(output, "\n");
    while (line != NULL && count < MAX_NETWORKS) {
        // Split the SSID and signal strength
        char *token = strtok(line, ":");
        if (token != NULL) {
            strcpy(networks[count].ssid, token);
            token = strtok(NULL, ":");
            if (token != NULL) {
                networks[count].signal_strength = atoi(token);
            }
            count++;
        }
        line = strtok(NULL, "\n");
    }

    return count;
}

// Function to display the scanned networks
void display_networks(NetworkInfo *networks, int count) {
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("%-30s | %s\n", "SSID", "Signal Strength (dBm)");
    printf("-------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s | %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    NetworkInfo networks[MAX_NETWORKS];
    int network_count;

    // Scan for networks and get their signal strengths
    network_count = parse_networks(networks);
    if (network_count <= 0) {
        printf("No networks found.\n");
        return EXIT_FAILURE;
    }

    // Display the available networks
    display_networks(networks, network_count);

    return EXIT_SUCCESS;
}