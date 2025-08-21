//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <limits.h>

// Structure to hold Wi-Fi network information
typedef struct {
    char ssid[32];
    int signal_strength; // In dBm
} WiFiNetwork;

// Function to execute a shell command and retrieve the output
char* execute_command(const char* cmd) {
    FILE* fp;
    char* output = malloc(1024);
    
    if(output == NULL) {
        perror("Unable to allocate memory");
        exit(EXIT_FAILURE);
    }

    // Run the command and open a pipe
    fp = popen(cmd, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        free(output);
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time
    if (fgets(output, 1024, fp) != NULL) {
        pclose(fp);
        return output;
    } else {
        pclose(fp);
        free(output);
        return NULL;
    }
}

// Function to parse the output of a scan for networks
int parse_networks(WiFiNetwork* networks, const char* buffer) {
    char* line;
    int count = 0;
    char* token;
    
    // Create a copy of buffer to use with strtok
    char* temp_buffer = strdup(buffer);
    line = strtok(temp_buffer, "\n");
    
    while (line != NULL && count < 10) {
        // Scan SSID and Signal Strength from the line
        token = strtok(line, " ");
        if (token != NULL) {
            strncpy(networks[count].ssid, token, sizeof(networks[count].ssid));
            token = strtok(NULL, " ");
            if (token != NULL) {
                networks[count].signal_strength = atoi(token);
            }
        }
        line = strtok(NULL, "\n");
        count++;
    }
    
    free(temp_buffer);
    return count;
}

// Function to display Wi-Fi networks
void display_networks(WiFiNetwork* networks, int count) {
    printf("Available Wi-Fi Networks:\n");
    printf("%-32s | Signal Strength (dBm)\n", "SSID");
    printf("-----------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-32s | %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

// Main function
int main(void) {
    WiFiNetwork networks[10];
    char command[] = "nmcli -f SSID,SIGNAL dev wifi"; // Command to list WiFi networks
    char* result;

    // Clear the network structures
    memset(networks, 0, sizeof(networks));

    // Execute the command to list Wi-Fi networks
    result = execute_command(command);
    
    if (result == NULL) {
        fprintf(stderr, "Failed to retrieve networks\n");
        return EXIT_FAILURE;
    }

    // Parse the output of the command
    int network_count = parse_networks(networks, result);
    
    // Display the networks
    display_networks(networks, network_count);
    
    // Clean up allocated memory
    free(result);
    return EXIT_SUCCESS;
}