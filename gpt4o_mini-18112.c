//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define COMMAND_BUFFER 256
#define OUTPUT_BUFFER 1024

// Function to execute a command and read its output
void execute_command(const char *command, char *output, size_t output_size) {
    FILE *fp;
    char buffer[COMMAND_BUFFER];
    output[0] = '\0';

    // Open the command for reading
    fp = popen(command, "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    // Read the output a line at a time - output it.
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strncat(output, buffer, output_size - strlen(output) - 1);
    }

    // Close the command stream
    pclose(fp);
}

// Function to parse and display the wireless networks from the output
void parse_and_display_networks(char *output) {
    const char *line;
    char *context;
    
    printf("Available Wireless Networks:\n");
    printf("-----------------------------------\n");

    line = strtok_r(output, "\n", &context);
    while (line != NULL) {
        if (strstr(line, "ESSID:") != NULL) {
            printf("%s\n", line);
        }
        line = strtok_r(NULL, "\n", &context);
    }

    printf("-----------------------------------\n");
}

int main() {
    char command[COMMAND_BUFFER];
    char output[OUTPUT_BUFFER];

    // Specify the command to scan for wireless networks
    const char *interface = "wlan0"; // Change to your wireless interface name if needed
    snprintf(command, sizeof(command), "iwlist %s scan | grep ESSID", interface);

    // Execute the command and capture its output
    execute_command(command, output, sizeof(output));

    // Parse and display the wireless networks
    parse_and_display_networks(output);

    return 0;
}