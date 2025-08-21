//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <errno.h>

// Function prototypes
void analyze_signal_strength(const char *interface);
void parse_signal_strength(const char *line);
void print_signal_info(float strength, const char *quality, const char *ssid, const char *mode);

#define BUFFER_SIZE 256
#define COMMAND_TEMPLATE "iwlist %s scan 2>/dev/null"

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <network_interface>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *interface = argv[1];
    analyze_signal_strength(interface);

    return 0;
}

// Analyze signal strength for the specified interface
void analyze_signal_strength(const char *interface) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), COMMAND_TEMPLATE, interface);

    // Open a pipe to the command
    FILE *fp = popen(command, "r");
    if (fp == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }

    char line[BUFFER_SIZE];
    while (fgets(line, sizeof(line), fp) != NULL) {
        parse_signal_strength(line);
    }

    if (pclose(fp) == -1) {
        perror("pclose failed");
        exit(EXIT_FAILURE);
    }
}

// Parse each line for signal strength information
void parse_signal_strength(const char *line) {
    if (strstr(line, "ESSID:") != NULL) {
        char *ssid_start, *ssid;
        ssid_start = strstr(line, "ESSID:\"") + 8; // Length of "ESSID:\""
        ssid = strtok(ssid_start, "\"");
        
        if (strstr(line, "Quality=") != NULL) {
            char *quality_start = strstr(line, "Quality=") + 8; // Length of "Quality="
            char *quality_end = strstr(quality_start, "/");
            char quality[BUFFER_SIZE];

            if (quality_end != NULL) {
                strncpy(quality, quality_start, quality_end - quality_start);
                quality[quality_end - quality_start] = '\0';
                
                float quality_value = atof(quality);

                // Signal level parsing logic
                if (strstr(line, "Signal level=") != NULL) {
                    float signal_level;
                    sscanf(strstr(line, "Signal level=") + 13, "%f", &signal_level);
                    
                    // Print formatted information
                    print_signal_info(signal_level, quality, ssid, "");
                }
            }
        }
    }
}

// Print the signal information
void print_signal_info(float strength, const char *quality, const char *ssid, const char *mode) {
    printf("SSID: %-30s | Signal Strength: %.1f dBm | Quality: %s\n", ssid, strength, quality);
}