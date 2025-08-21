//GPT-4o-mini DATASET v1.0 Category: Wireless Network Scanner ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_NETWORKS 50
#define MAX_SSID_LEN 32

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
} Network;

void gather_networks(Network networks[], int *count) {
    FILE *fp;
    char path[1035];

    /* Open the command for reading. */
    fp = popen("nmcli -t -f SSID,SIGNAL dev wifi", "r");
    if (fp == NULL) {
        fprintf(stderr, "Failed to run command\n");
        exit(1);
    }

    /* Read the output a line at a time - exit on error or EOF. */
    while (fgets(path, sizeof(path) - 1, fp) != NULL) {
        char *token = strtok(path, ":");
        if (token != NULL) {
            strcpy(networks[*count].ssid, token);
            token = strtok(NULL, ":");
            if (token != NULL) {
                networks[*count].signal_strength = atoi(token);
                (*count)++;
                if (*count >= MAX_NETWORKS) {
                    break; // Prevent overflow
                }
            }
        }
    }

    /* Close the command. */
    pclose(fp);
}

void display_networks(const Network networks[], int count) {
    printf("Available Wireless Networks:\n");
    printf("%-30s %s\n", "SSID", "Signal Strength (%)");
    printf("------------------------------------------\n");

    for (int i = 0; i < count; i++) {
        printf("%-30s %d\n", networks[i].ssid, networks[i].signal_strength);
    }
}

int main() {
    Network networks[MAX_NETWORKS];
    int network_count = 0;

    gather_networks(networks, &network_count);
    display_networks(networks, network_count);

    return 0;
}