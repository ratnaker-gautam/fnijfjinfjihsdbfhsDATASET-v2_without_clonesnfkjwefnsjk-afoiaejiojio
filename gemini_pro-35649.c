//GEMINI-pro DATASET v1.0 Category: Wireless Network Scanner ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of networks to store
#define MAX_NETWORKS 100

// Define the maximum length of a network name
#define MAX_NAME_LENGTH 32

// Define the maximum length of a network password
#define MAX_PASSWORD_LENGTH 64

// Define the structure of a network
typedef struct {
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int strength;
} Network;

// Define the function to scan for wireless networks
int scan_networks(Network* networks) {
    // Initialize the number of networks to 0
    int num_networks = 0;

    // Scan for wireless networks using the iwlist command
    FILE* fp = popen("sudo iwlist wlan0 scan", "r");
    if (fp == NULL) {
        perror("popen");
        return -1;
    }

    // Parse the output of the iwlist command
    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        // Check if the line contains the name of a network
        if (strstr(line, "ESSID:") != NULL) {
            // Get the name of the network
            char* name = strchr(line, '"') + 1;
            char* end = strchr(name, '"');
            *end = '\0';

            // Check if the network is already in the list
            int found = 0;
            for (int i = 0; i < num_networks; i++) {
                if (strcmp(networks[i].name, name) == 0) {
                    found = 1;
                    break;
                }
            }

            // If the network is not already in the list, add it
            if (!found) {
                strcpy(networks[num_networks].name, name);
                num_networks++;
            }
        }

        // Check if the line contains the signal strength of a network
        if (strstr(line, "Signal level:") != NULL) {
            // Get the signal strength of the network
            char* strength = strchr(line, '=') + 1;
            *strength = '\0';

            // Convert the signal strength to an integer
            int strength_int = atoi(strength);

            // Set the signal strength of the network
            networks[num_networks - 1].strength = strength_int;
        }
    }

    // Close the pipe
    pclose(fp);

    // Return the number of networks
    return num_networks;
}

// Define the function to print the list of networks
void print_networks(Network* networks, int num_networks) {
    // Print the header
    printf("--------------------------------------------------------------------------------\n");
    printf("| %-32s | %-64s | %-8s |\n", "Name", "Password", "Strength");
    printf("--------------------------------------------------------------------------------\n");

    // Print the networks
    for (int i = 0; i < num_networks; i++) {
        printf("| %-32s | %-64s | %-8d |\n", networks[i].name, networks[i].password, networks[i].strength);
    }

    // Print the footer
    printf("--------------------------------------------------------------------------------\n");
}

// Define the main function
int main() {
    // Create an array of networks
    Network networks[MAX_NETWORKS];

    // Scan for wireless networks
    int num_networks = scan_networks(networks);
    if (num_networks == -1) {
        return -1;
    }

    // Print the list of networks
    print_networks(networks, num_networks);

    return 0;
}