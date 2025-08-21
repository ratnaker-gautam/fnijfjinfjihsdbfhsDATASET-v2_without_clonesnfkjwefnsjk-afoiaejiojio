//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SSID_LENGTH 32
#define MAX_PASSWORD_LENGTH 64
#define MAX_NETWORKS 10
#define MIN_SIGNAL_STRENGTH -100

typedef struct {
    char ssid[MAX_SSID_LENGTH+1];
    char password[MAX_PASSWORD_LENGTH+1];
    int signal_strength;
} Network;

int main() {
    char input[1024];
    Network networks[MAX_NETWORKS];
    int num_networks = 0;
    int i;

    for (i = 0; i < MAX_NETWORKS; i++) {
        networks[i].signal_strength = MIN_SIGNAL_STRENGTH;
    }

    printf("Enter Wi-Fi network SSIDs and passwords, one per line:\n");
    fgets(input, sizeof(input), stdin);

    char *token = strtok(input, "\n");
    while (token!= NULL) {
        if (num_networks >= MAX_NETWORKS) {
            printf("Maximum number of networks reached.\n");
            break;
        }

        int j;
        for (j = 0; j < strlen(token); j++) {
            if (!isalpha(token[j])) {
                printf("Invalid SSID: %s\n", token);
                break;
            }
        }

        if (j == strlen(token)) {
            strncpy(networks[num_networks].ssid, token, MAX_SSID_LENGTH);
            printf("Enter password for %s:\n", networks[num_networks].ssid);
            fgets(input, sizeof(input), stdin);
            strncpy(networks[num_networks].password, input, MAX_PASSWORD_LENGTH);
            networks[num_networks].signal_strength = MIN_SIGNAL_STRENGTH;
            num_networks++;
        }

        token = strtok(NULL, "\n");
    }

    printf("Wi-Fi networks:\n");
    for (i = 0; i < num_networks; i++) {
        printf("%s (%d)\n", networks[i].ssid, networks[i].signal_strength);
    }

    return 0;
}