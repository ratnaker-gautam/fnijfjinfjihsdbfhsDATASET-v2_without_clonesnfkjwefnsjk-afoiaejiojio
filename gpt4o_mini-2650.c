//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_AP 100
#define COMMAND_BUFFER 256
#define OUTPUT_BUFFER 1024

typedef struct {
    char ssid[32];           // Store SSID
    int signal_strength;     // Store signal strength
} AccessPoint;

// Function to execute system command and capture output
void execute_command(const char *command, char *output) {
    FILE *fp;
    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }
    fgets(output, OUTPUT_BUFFER, fp);
    pclose(fp);
}

// Function to parse the iwlist command output
int parse_wifi_output(const char *output, AccessPoint *ap_list) {
    char *line;
    int ap_count = 0;
    
    // Copy the received output to a mutable buffer
    char buffer[OUTPUT_BUFFER];
    strcpy(buffer, output);
    
    // Use strtok to parse output line by line
    line = strtok(buffer, "\n");
    while (line != NULL && ap_count < MAX_AP) {
        // Find SSID
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", ap_list[ap_count].ssid);
        }
        
        // Find Signal level
        if (strstr(line, "Signal level=") != NULL) {
            sscanf(line, " Signal level=%d", &ap_list[ap_count].signal_strength);
            ap_count++;
        }
        line = strtok(NULL, "\n"); // Move to next line
    }
    return ap_count; // Return total number of Access Points found
}

// Main function
int main() {
    AccessPoint ap_list[MAX_AP];
    char command[COMMAND_BUFFER];
    char output[OUTPUT_BUFFER];
    
    // Print intro message
    printf("Wi-Fi Signal Strength Analyzer\n");
    printf("---------------------------------\n");
    
    // Construct the command to retrieve the Wi-Fi signal strength using iwlist
    snprintf(command, sizeof(command), "sudo iwlist scan");
    
    // Execute command and get the result
    execute_command(command, output);
    
    // Parse the output
    int total_aps = parse_wifi_output(output, ap_list);
    
    // Display results
    if (total_aps == 0) {
        printf("No Access Points found!\n");
    } else {
        printf("Found %d Access Points:\n", total_aps);
        printf("%-32s %s\n", "SSID", "Signal Strength (dBm)");
        printf("---------------------------------\n");
        
        for (int i = 0; i < total_aps; i++) {
            printf("%-32s %d\n", ap_list[i].ssid, ap_list[i].signal_strength);
        }
    }
    
    return 0;
}