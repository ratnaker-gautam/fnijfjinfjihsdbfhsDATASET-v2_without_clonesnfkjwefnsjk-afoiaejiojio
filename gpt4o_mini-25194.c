//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>

#define BUF_SIZE 2048
#define MAX_NETWORKS 100
#define MAC_LENGTH 18
#define SSID_LENGTH 32

typedef struct {
    char mac[MAC_LENGTH];
    char ssid[SSID_LENGTH];
} Network;

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int is_valid_mac(const char *mac) {
    for (int i = 0; i < MAC_LENGTH - 1; i++) {
        if (i % 3 == 2) {
            if (mac[i] != ':') return 0;
        } else {
            if (!isxdigit(mac[i])) return 0;
        }
    }
    return 1;
}

void extract_networks(char *buf, Network networks[], int *count) {
    char *line = strtok(buf, "\n");
    while (line != NULL && *count < MAX_NETWORKS) {
        if (strstr(line, "Cell") != NULL) {
            sscanf(line, "%*s %*s %s", networks[*count].mac);
            if (!is_valid_mac(networks[*count].mac)) {
                line = strtok(NULL, "\n");
                continue;
            }
            line = strtok(NULL, "\n");
            if (line && strstr(line, "ESSID")) {
                sscanf(line, "%*s %*s \"%[^\"]\"", networks[*count].ssid);
                (*count)++;
            }
        }
        line = strtok(NULL, "\n");
    }
}

void display_networks(Network networks[], int count) {
    printf("\nAvailable Networks:\n");
    printf("%-20s %-30s\n", "MAC Address", "SSID");
    printf("----------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-30s\n", networks[i].mac, networks[i].ssid);
    }
}

int main() {
    char command[] = "sudo iwlist scan 2>/dev/null";
    FILE *fp;
    char output[BUF_SIZE];
    int network_count = 0;
    
    Network networks[MAX_NETWORKS];

    if ((fp = popen(command, "r")) == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    // Read the output a line at a time
    while (fgets(output, sizeof(output), fp) != NULL) {
        trim_newline(output);
        extract_networks(output, networks, &network_count);
    }
    
    // Close the command stream
    pclose(fp);

    // Display available networks
    display_networks(networks, network_count);

    return 0;
}