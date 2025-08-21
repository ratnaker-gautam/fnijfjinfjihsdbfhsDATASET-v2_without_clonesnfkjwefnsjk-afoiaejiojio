//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 256
#define SIGNAL_INFO_CMD "iwconfig 2>/dev/null"

void print_usage() {
    printf("Usage: wifi_signal_analyzer\n");
    printf("This program analyzes the WiFi signal strength of connected networks.\n");
}

void parse_signal_quality(const char* buffer) {
    char* token = strtok(strdup(buffer), "\n"); // Use strdup to safely modify the buffer
    char* ssid = NULL;
    char* quality = NULL;

    while (token != NULL) {
        if (strstr(token, "ESSID:") != NULL) {
            ssid = strchr(token, ':') + 2; // skip ": " to get the SSID
        }
        if (strstr(token, "Quality=") != NULL) {
            quality = strchr(token, '=') + 1; // skip "=" to get the quality
            printf("SSID: %s\n", ssid);
            printf("Signal Quality: %s\n", quality);
            break; // We only need the first quality under the first found SSID
        }
        token = strtok(NULL, "\n");
    }

    free((void*)(token - strlen(buffer))); // free memory allocated by strdup
}

void analyze_wifi_signal() {
    FILE* fp;
    char buffer[BUFFER_SIZE];

    // Execute the command to get Wi-Fi status
    fp = popen(SIGNAL_INFO_CMD, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command: %s\n", SIGNAL_INFO_CMD);
        exit(EXIT_FAILURE);
    }

    printf("Wi-Fi Signal Strength Analysis:\n");
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strstr(buffer, "Link Quality=") != NULL) {
            parse_signal_quality(buffer);
        }
    }

    // Close the command stream
    if (pclose(fp) == -1) {
        fprintf(stderr, "Failed to close command stream.\n");
        exit(EXIT_FAILURE);
    }
}

int main(int argc, char* argv[]) {
    if (argc > 1) {
        print_usage();
        return EXIT_FAILURE;
    }
    
    analyze_wifi_signal();

    return EXIT_SUCCESS;
}