//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define WIRELESS_INTERFACE "wlan0" // Change this to your wireless interface if needed

void execute_command(const char *command, char *output) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(EXIT_FAILURE);
    }

    while (fgets(output, BUFFER_SIZE, fp) != NULL) {
        // Do nothing, just read the output
    }

    pclose(fp);
}

void parse_signal_strength(char *line, int *strength) {
    char *start;
    if ((start = strstr(line, "signal:")) != NULL) {
        *strength = atoi(start + 7); // Skip to after "signal:"
    }
}

void analyze_signal_strength(char *ssid, int strength) {
    printf("SSID: %s | Signal Strength: %d dBm\n", ssid, strength);
    
    if (strength > -50) {
        printf("Excellent Signal!\n");
    } else if (strength > -60) {
        printf("Good Signal!\n");
    } else if (strength > -70) {
        printf("Fair Signal, might be unstable.\n");
    } else {
        printf("Weak Signal, consider moving closer.\n");
    }
}

void fetch_and_analyze_signal_strength() {
    char command[BUFFER_SIZE];
    char output[BUFFER_SIZE];
    snprintf(command, sizeof(command), "iw dev %s scan | grep -e 'SSID' -e 'signal'", WIRELESS_INTERFACE);

    execute_command(command, output);

    char *line = strtok(output, "\n");
    char current_ssid[BUFFER_SIZE];
    int current_strength = 0;
    
    while (line != NULL) {
        if (strstr(line, "SSID:") != NULL) {
            if (current_strength != 0) {
                analyze_signal_strength(current_ssid, current_strength);
            }
            sscanf(line, "SSID: %s", current_ssid);
            current_strength = 0; // Reset strength for the next SSID
        } else {
            parse_signal_strength(line, &current_strength);
        }
        line = strtok(NULL, "\n");
    }

    if (current_strength != 0) {
        analyze_signal_strength(current_ssid, current_strength);
    }
}

int main(void) {
    printf("Wi-Fi Signal Strength Analyzer\n");
    while (1) {
        fetch_and_analyze_signal_strength();
        printf("\nPress Ctrl+C to exit...\n");
        sleep(5); // Wait a few seconds before the next scan
    }
    return EXIT_SUCCESS;
}