//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SSID_LENGTH 32
#define MAX_PASSWORD_LENGTH 64
#define MAX_NETWORKS 10

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int signal_strength;
} network_t;

int main() {
    network_t networks[MAX_NETWORKS];
    int num_networks = 0;

    printf("Welcome to the Sherlock Holmes Wi-Fi Signal Strength Analyzer!\n");
    printf("Please enter the SSID and password for each network you wish to analyze:\n");

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *ssid_ptr = strtok(input, ":");
        char *password_ptr = strtok(NULL, ":");

        if (ssid_ptr == NULL || password_ptr == NULL) {
            printf("Invalid input format. Please enter the SSID and password in the format 'SSID:password'\n");
            continue;
        }

        strcpy(networks[num_networks].ssid, ssid_ptr);
        strcpy(networks[num_networks].password, password_ptr);
        networks[num_networks].signal_strength = 0;
        num_networks++;

        if (num_networks >= MAX_NETWORKS) {
            printf("Maximum number of networks reached. Analysis will begin.\n");
            break;
        }
    }

    printf("Analyzing Wi-Fi signal strengths...\n");
    for (int i = 0; i < num_networks; i++) {
        char command[100];
        sprintf(command, "iwconfig %s | grep 'Link Quality' | awk '{print $2}'", networks[i].ssid);

        FILE *fp = popen(command, "r");
        if (fp == NULL) {
            printf("Error executing command.\n");
            continue;
        }

        char result[10];
        fgets(result, sizeof(result), fp);
        pclose(fp);

        networks[i].signal_strength = atoi(result);
        printf("Network '%s' has a signal strength of %d.\n", networks[i].ssid, networks[i].signal_strength);
    }

    return 0;
}