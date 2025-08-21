//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_OUTPUT 4096
#define MAX_NETWORKS 100

typedef struct {
    char ssid[32];
    char quality[16];
    char frequency[16];
} Network;

void parse_output(const char *output, Network networks[], int *num_networks) {
    char *line = strtok(output, "\n");
    while (line && *num_networks < MAX_NETWORKS) {
        if (strstr(line, "ESSID:") != NULL) {
            sscanf(line, " ESSID:\"%[^\"]\"", networks[*num_networks].ssid);
        } else if (strstr(line, "Quality=") != NULL) {
            sscanf(line, " Quality=%[^ ]", networks[*num_networks].quality);
        } else if (strstr(line, "Frequency:") != NULL) {
            sscanf(line, " Frequency:%s", networks[*num_networks].frequency);
            (*num_networks)++;
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(Network networks[], int num_networks) {
    printf("\nAvailable Wireless Networks:\n");
    printf("----------------------------------------\n");
    printf("| %s | %s | %s |\n", "SSID", "Quality", "Frequency");
    printf("----------------------------------------\n");

    for (int i = 0; i < num_networks; i++) {
        printf("| %-32s | %-7s | %-10s |\n", networks[i].ssid, networks[i].quality, networks[i].frequency);
    }
    printf("----------------------------------------\n");
}

int main() {
    char command[] = "sudo iwlist scanning 2>/dev/null";  // Suppress error messages
    char output[MAX_OUTPUT];
    FILE *fp;

    // Execute the command
    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        return 1;
    }

    // Read the output
    size_t index = 0;
    while (fgets(output + index, sizeof(output) - index, fp) != NULL) {
        index += strlen(output + index);
        if (index >= sizeof(output) - 1) break;
    }
    pclose(fp);

    // Prepare to parse the output
    Network networks[MAX_NETWORKS];
    int num_networks = 0;

    // Parse the command output and populate the network structures
    parse_output(output, networks, &num_networks);

    // Display the found networks
    display_networks(networks, num_networks);

    return 0;
}