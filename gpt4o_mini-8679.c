//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to execute a command and open a pipe to read the output
void execute_command(const char *command) {
    FILE *fp;
    char result[256];

    // Open pipe to the command
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the output a line at a time
    while (fgets(result, sizeof(result), fp) != NULL) {
        printf("%s", result);
    }

    // Close the pipe
    pclose(fp);
}

// Function to scan wireless networks
void scan_networks(const char *interface) {
    char command[256];
    snprintf(command, sizeof(command), "sudo iwlist %s scan", interface);
    execute_command(command);
}

// Function to display help information
void display_help() {
    printf("Wireless Network Scanner\n");
    printf("------------------------\n");
    printf("Usage: ./wifiscanner <interface>\n");
    printf("Example: ./wifiscanner wlan0\n");
    printf("Make sure you run the program with sufficient privileges.\n");
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        display_help();
        return 1;
    }

    // Get the network interface from command line arguments
    const char *interface = argv[1];

    // Scan for networks
    printf("Scanning for wireless networks on interface %s...\n", interface);
    scan_networks(interface);
    
    printf("Scan completed.\n");
    return 0;
}