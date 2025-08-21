//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SSID_LENGTH 32
#define MAX_PASSWORD_LENGTH 64
#define MAX_SSID_LIST_SIZE 10
#define MAX_PASSWORD_LIST_SIZE 10
#define MAX_SIGNAL_STRENGTH 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int signal_strength;
} wifi_network_t;

void add_wifi_network(wifi_network_t networks[], int size, const char* ssid, const char* password, int signal_strength) {
    if (size >= MAX_SSID_LIST_SIZE) {
        printf("Error: Maximum number of SSIDs reached.\n");
        return;
    }

    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(networks[i].ssid, ssid) == 0) {
            printf("Error: SSID already exists.\n");
            return;
        }
    }

    strcpy(networks[size].ssid, ssid);
    strcpy(networks[size].password, password);
    networks[size].signal_strength = signal_strength;
    size++;
}

void remove_wifi_network(wifi_network_t networks[], int size, const char* ssid) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(networks[i].ssid, ssid) == 0) {
            memmove(&networks[i], &networks[i + 1], sizeof(wifi_network_t) * (size - i - 1));
            size--;
            break;
        }
    }
}

void list_wifi_networks(wifi_network_t networks[], int size) {
    if (size == 0) {
        printf("No SSIDs found.\n");
        return;
    }

    printf("SSID\tPassword\tSignal Strength\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%s\t%d\n", networks[i].ssid, networks[i].password, networks[i].signal_strength);
    }
}

int main() {
    wifi_network_t networks[MAX_SSID_LIST_SIZE];
    int size = 0;

    add_wifi_network(networks, size, "MyWiFi", "password123", 80);
    add_wifi_network(networks, size, "NeighborWiFi", "password456", 60);

    list_wifi_networks(networks, size);

    remove_wifi_network(networks, size, "NeighborWiFi");

    list_wifi_networks(networks, size);

    return 0;
}