//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NETWORKS 100
#define BUFFER_SIZE 1024

typedef struct {
    char ssid[33]; // SSID max length is 32 characters + null terminator
    char signal_level[8];
} Network;

void trim_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int parse_networks(const char *buffer, Network *networks, int *num_networks) {
    char *line;
    char net_buffer[BUFFER_SIZE];
    char *token;
    
    strncpy(net_buffer, buffer, BUFFER_SIZE);
    line = strtok(net_buffer, "\n");
    
    while (line != NULL && *num_networks < MAX_NETWORKS) {
        token = strtok(line, " ");
        int field_count = 0;

        while (token != NULL) {
            if (field_count == 4) { // Assuming SSID is the fifth item by iwlist parsing
                strcpy(networks[*num_networks].ssid, token);
            } else if (field_count == 6) { // Assuming Signal Level is the seventh item
                strcpy(networks[*num_networks].signal_level, token);
            }
            token = strtok(NULL, " ");
            field_count++;
        }

        (*num_networks)++;
        line = strtok(NULL, "\n");
    }

    return *num_networks;
}

void execute_iwlist(Network *networks, int *num_networks) {
    FILE *fp;
    char command[] = "sudo iwlist wlan0 scan 2>/dev/null"; // Change wlan0 to your wireless interface
    char buffer[BUFFER_SIZE];

    fp = popen(command, "r");
    if (fp == NULL) {
        perror("Failed to run iwlist command");
        exit(EXIT_FAILURE);
    }

    // Read the output a line at a time - output it.
    char output[BUFFER_SIZE * MAX_NETWORKS];
    output[0] = '\0';
    
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        strcat(output, buffer);
    }

    pclose(fp);

    parse_networks(output, networks, num_networks);
}

void print_networks(Network *networks, int num_networks) {
    printf("\nAvailable Networks:\n");
    printf("SSID                             | Signal Level\n");
    printf("---------------------------------|--------------\n");

    for (int i = 0; i < num_networks; i++) {
        printf("%-32s | %s\n", networks[i].ssid, networks[i].signal_level);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int num_networks = 0;

    execute_iwlist(networks, &num_networks);

    if (num_networks == 0) {
        printf("No networks found.\n");
    } else {
        print_networks(networks, num_networks);
    }

    return 0;
}