//GPT-4o-mini DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define SSID_LEN 32
#define SIGNAL_LEN 8

typedef struct {
    char ssid[SSID_LEN];
    char signal_strength[SIGNAL_LEN];
} WiFiNetwork;

void clear_screen() {
    // Function to clear the console screen.
    printf("\033[H\033[J");
}

void run_command(const char *command, char *output, int max_size) {
    // Function to execute a system command and capture its output.
    FILE *fp;
    if ((fp = popen(command, "r")) == NULL) {
        perror("popen failed");
        exit(EXIT_FAILURE);
    }
    fread(output, sizeof(char), max_size - 1, fp);
    output[max_size - 1] = '\0'; // Ensure null-termination
    pclose(fp);
}

void parse_output(const char *output, WiFiNetwork networks[], int *network_count) {
    // Function to parse the output of the command and fill the networks array.
    char *line;
    char buffer[256];
    char ssid[SSID_LEN], signal[SIGNAL_LEN];
    *network_count = 0;
    
    // Use strtok to parse the output line by line
    strcpy(buffer, output);
    line = strtok(buffer, "\n");
    
    while (line != NULL && *network_count < MAX_NETWORKS) {
        if (sscanf(line, "%31[^ ] %7s", ssid, signal) == 2) {
            strncpy(networks[*network_count].ssid, ssid, SSID_LEN);
            strncpy(networks[*network_count].signal_strength, signal, SIGNAL_LEN);
            (*network_count)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(const WiFiNetwork networks[], int network_count) {
    // Function to display the available networks and their signal strength.
    printf("\nAvailable Wi-Fi Networks:\n");
    printf("+---------------------------------+----------------+\n");
    printf("| SSID                            | Signal Strength |\n");
    printf("+---------------------------------+----------------+\n");
    
    for (int i = 0; i < network_count; i++) {
        printf("| %-31s | %-14s |\n", networks[i].ssid, networks[i].signal_strength);
    }
    printf("+---------------------------------+----------------+\n");
}

int main() {
    char command[] = "nmcli -f SSID,SIGNAL device wifi list";
    char output[2048]; // Buffer for command output
    WiFiNetwork networks[MAX_NETWORKS];
    int network_count;

    // Main loop of the program
    while (1) {
        clear_screen();
        run_command(command, output, sizeof(output));
        parse_output(output, networks, &network_count);
        display_networks(networks, network_count);
        
        // Wait for user input to refresh
        printf("\nPress Enter to refresh or type 'exit' to quit...");
        char input[10];
        fgets(input, sizeof(input), stdin);
        if (strncmp(input, "exit", 4) == 0) {
            break;
        }
    }

    return 0;
}