//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_NETWORKS 100
#define MAX_SSID_LENGTH 32
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    int signal_strength;
} WiFiNetwork;

void clear_screen() {
    printf("\033[H\033[J");
}

void print_networks(WiFiNetwork networks[], int count) {
    clear_screen();
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("---------------------------------\n");
    printf("%-32s  %s\n", "SSID", "Signal Strength (dBm)");
    printf("---------------------------------\n");
    for (int i = 0; i < count; ++i) {
        printf("%-32s  %d\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("---------------------------------\n");
}

int run_command(const char *command, char *output, size_t output_size) {
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen failed");
        return -1;
    }

    size_t total_read = 0;
    while (fgets(output + total_read, output_size - total_read, fp) != NULL) {
        total_read += strlen(output + total_read);
        if (total_read >= output_size - 1) {
            break;
        }
    }

    output[total_read] = '\0';  // Null-terminate the output
    int return_code = pclose(fp);
    return return_code;
}

int parse_networks(const char *output, WiFiNetwork networks[]) {
    int count = 0;
    char *line = strtok((char *)output, "\n");
    while (line != NULL && count < MAX_NETWORKS) {
        char ssid[MAX_SSID_LENGTH];
        int signal_strength;

        if (sscanf(line, "%s %d", ssid, &signal_strength) == 2) {
            strncpy(networks[count].ssid, ssid, MAX_SSID_LENGTH);
            networks[count].signal_strength = signal_strength;
            count++;
        }

        line = strtok(NULL, "\n");
    }
    return count;
}

void perform_scan() {
    char command[MAX_COMMAND_LENGTH];
    snprintf(command, sizeof(command), "iwlist wlan0 scan | awk -F: '/ESSID/ {printf \"%s %d\\n\", $2, $3}' | grep -v '^\\s*$'");

    char output[4096];
    int result = run_command(command, output, sizeof(output));

    if (result != 0) {
        fprintf(stderr, "Failed to run command.\n");
        return;
    }

    WiFiNetwork networks[MAX_NETWORKS];
    int network_count = parse_networks(output, networks);

    print_networks(networks, network_count);
}

int main() {
    while (1) {
        perform_scan();
        sleep(10);  // Wait for 10 seconds before the next scan
    }

    return 0;
}