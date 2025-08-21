//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to execute the command and get the output
void execute_command(const char *command) {
    char buffer[128];
    FILE *fp;
    
    // Open the command for reading
    fp = popen(command, "r");
    if (fp == NULL) {
        printf("Failed to run command\n");
        exit(1);
    }

    // Read the output a line at a time
    printf("Available Wi-Fi Networks and their Signal Strengths:\n");
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        printf("%s", buffer);
    }

    // Close the process
    pclose(fp);
}

// Function to parse the output from iwlist and display the networks
void parse_iwlist_output(const char *output) {
    char *line;
    char *token;
    const char *delim = " \t\n";
    
    // Create a copy of output to manipulate
    char *copy = strdup(output);
    
    line = strtok(copy, "\n");
    while (line != NULL) {
        if (strstr(line, "SSID:") != NULL) {
            printf("Network: %s\n", line + strlen("SSID: "));
        } else if (strstr(line, "Signal level=") != NULL) {
            token = strtok(line, delim);
            while (token != NULL) {
                if (strstr(token, "level=") != NULL) {
                    printf("Signal Strength: %s\n", token + strlen("level="));
                }
                token = strtok(NULL, delim);
            }
        }
        line = strtok(NULL, "\n");
    }

    free(copy);
}

int main() {
    const char *interface_name = "wlan0"; // Change to your wireless interface
    char command[256];

    // Prepare the iwlist command
    snprintf(command, sizeof(command), "sudo iwlist %s scan", interface_name);

    // Execute the command and capture the output
    execute_command(command);

    // Here you would want to parse the output but since 
    // we already print it above for visibility,
    // I'll just show a separate parser function
    printf("\nParsing Wi-Fi data:\n");
    // Note: In reality, you'd fetch the output from the command and then pass it to parse_iwlist_output
    // Here we could use a mockup output for illustrative purposes
    const char *mock_output = "Cell 01 - Address: 00:14:22:01:23:45\n"
                              "          ESSID:\"TestNetwork\"\n"
                              "          Signal level=-70 dBm\n"
                              "Cell 02 - Address: 00:14:22:01:23:46\n"
                              "          ESSID:\"AnotherNetwork\"\n"
                              "          Signal level=-40 dBm\n";
    parse_iwlist_output(mock_output);

    return 0;
}