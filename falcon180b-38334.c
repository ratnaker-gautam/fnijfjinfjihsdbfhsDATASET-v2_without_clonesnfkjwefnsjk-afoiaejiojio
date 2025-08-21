//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SSID_LENGTH 32
#define MAX_BSSID_LENGTH 18

#define MAX_NUM_NETWORKS 100
#define MAX_NUM_BSSIDS 100

typedef struct {
    char ssid[MAX_SSID_LENGTH];
    char bssid[MAX_BSSID_LENGTH];
    int signal_strength;
} Network;

typedef struct {
    Network networks[MAX_NUM_NETWORKS];
    int num_networks;
} NetworkList;

void add_network(NetworkList *list, char *ssid, char *bssid, int signal_strength) {
    if (list->num_networks >= MAX_NUM_NETWORKS) {
        printf("Error: Maximum number of networks reached.\n");
        return;
    }

    strcpy(list->networks[list->num_networks].ssid, ssid);
    strcpy(list->networks[list->num_networks].bssid, bssid);
    list->networks[list->num_networks].signal_strength = signal_strength;

    list->num_networks++;
}

void print_network_list(NetworkList *list) {
    printf("Network List:\n");
    printf("--------------------\n");
    printf("SSID\tBSSID\tSignal Strength\n");

    for (int i = 0; i < list->num_networks; i++) {
        printf("%s\t%s\t%d\n", list->networks[i].ssid, list->networks[i].bssid, list->networks[i].signal_strength);
    }
}

int main() {
    NetworkList list = { { { "\0", "\0", 0 } }, 0 };

    char *ssid = "MyWiFiNetwork";
    char *bssid = "AB:CD:EF:12:34:56";
    int signal_strength = -70;

    add_network(&list, ssid, bssid, signal_strength);

    print_network_list(&list);

    return 0;
}