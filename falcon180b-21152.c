//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>

#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18
#define MAX_CHANNEL_NUM 14
#define MAX_SIGNAL_STR_LEN 10
#define MAX_SECURITY_STR_LEN 20
#define MAX_SSID_HISTORY_SIZE 10
#define MAX_BSSID_HISTORY_SIZE 10
#define MAX_CHANNEL_HISTORY_SIZE 10
#define MAX_SIGNAL_HISTORY_SIZE 10
#define MAX_SECURITY_HISTORY_SIZE 10

typedef struct {
    char ssid[MAX_SSID_LEN];
    char bssid[MAX_BSSID_LEN];
    int channel;
    int signal;
    char security[MAX_SECURITY_STR_LEN];
} wireless_network;

int main(int argc, char **argv) {
    int num_networks = 0;
    wireless_network networks[MAX_SSID_HISTORY_SIZE];
    char input[1024];
    char *token;
    int i;

    for (i = 0; i < MAX_SSID_HISTORY_SIZE; i++) {
        memset(&networks[i], 0, sizeof(wireless_network));
    }

    while (fgets(input, sizeof(input), stdin)) {
        token = strtok(input, ",");
        if (token == NULL) {
            continue;
        }

        if (num_networks >= MAX_SSID_HISTORY_SIZE) {
            break;
        }

        strcpy(networks[num_networks].ssid, token);
        networks[num_networks].bssid[0] = '\0';
        networks[num_networks].channel = -1;
        networks[num_networks].signal = -1;
        networks[num_networks].security[0] = '\0';

        token = strtok(NULL, ",");
        if (token!= NULL) {
            strcpy(networks[num_networks].bssid, token);
        }

        token = strtok(NULL, ",");
        if (token!= NULL) {
            networks[num_networks].channel = atoi(token);
        }

        token = strtok(NULL, ",");
        if (token!= NULL) {
            networks[num_networks].signal = atoi(token);
        }

        token = strtok(NULL, ",");
        if (token!= NULL) {
            strncpy(networks[num_networks].security, token, sizeof(networks[num_networks].security) - 1);
        }

        num_networks++;
    }

    printf("Number of networks scanned: %d\n", num_networks);

    for (i = 0; i < num_networks; i++) {
        printf("SSID: %s\n", networks[i].ssid);
        printf("BSSID: %s\n", networks[i].bssid);
        printf("Channel: %d\n", networks[i].channel);
        printf("Signal: %d\n", networks[i].signal);
        printf("Security: %s\n\n", networks[i].security);
    }

    return 0;
}