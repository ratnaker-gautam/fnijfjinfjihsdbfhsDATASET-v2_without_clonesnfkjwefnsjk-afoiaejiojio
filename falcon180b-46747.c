//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define TRUE 1
#define FALSE 0
#define MAX_SSID_LENGTH 32
#define MAX_BSSID_LENGTH 18
#define MAX_NUM_OF_NETWORKS 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char bssid[MAX_BSSID_LENGTH];
    int signal_strength;
    int frequency;
} Network;

int num_of_networks = 0;
Network networks[MAX_NUM_OF_NETWORKS];

void add_network(char *ssid, char *bssid, int signal_strength, int frequency) {
    if (num_of_networks >= MAX_NUM_OF_NETWORKS) {
        printf("Error: Maximum number of networks reached.\n");
        return;
    }

    strcpy(networks[num_of_networks].ssid, ssid);
    strcpy(networks[num_of_networks].bssid, bssid);
    networks[num_of_networks].signal_strength = signal_strength;
    networks[num_of_networks].frequency = frequency;

    num_of_networks++;
}

void print_networks() {
    printf("Number of networks: %d\n", num_of_networks);

    for (int i = 0; i < num_of_networks; i++) {
        printf("Network %d:\n", i+1);
        printf("SSID: %s\n", networks[i].ssid);
        printf("BSSID: %s\n", networks[i].bssid);
        printf("Signal strength: %d\n", networks[i].signal_strength);
        printf("Frequency: %d MHz\n", networks[i].frequency);
        printf("\n");
    }
}

int main() {
    int choice;

    do {
        printf("Wi-Fi Signal Strength Analyzer\n");
        printf("1. Add network\n");
        printf("2. Print networks\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char ssid[MAX_SSID_LENGTH];
            char bssid[MAX_BSSID_LENGTH];
            int signal_strength;
            int frequency;

            printf("Enter SSID: ");
            scanf("%s", ssid);

            printf("Enter BSSID: ");
            scanf("%s", bssid);

            printf("Enter signal strength (0-100): ");
            scanf("%d", &signal_strength);

            printf("Enter frequency (in MHz): ");
            scanf("%d", &frequency);

            add_network(ssid, bssid, signal_strength, frequency);
            break;

        case 2:
            print_networks();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }

    } while (TRUE);

    return 0;
}