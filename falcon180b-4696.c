//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: dynamic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <sys/time.h>
#include <time.h>

#define MAX_SSID_LEN 32
#define MAX_BSSID_LEN 18
#define MAX_DATA_RATE 100
#define MAX_FREQUENCY 100
#define MAX_SIGNAL_STRENGTH 100

struct wifi_data {
    char ssid[MAX_SSID_LEN];
    char bssid[MAX_BSSID_LEN];
    int data_rate;
    int frequency;
    int signal_strength;
};

struct wifi_data *wifi_list;
int wifi_count = 0;

void add_wifi_data(char *ssid, char *bssid, int data_rate, int frequency, int signal_strength) {
    wifi_list = realloc(wifi_list, sizeof(struct wifi_data) * ++wifi_count);
    strncpy(wifi_list[wifi_count - 1].ssid, ssid, MAX_SSID_LEN);
    strncpy(wifi_list[wifi_count - 1].bssid, bssid, MAX_BSSID_LEN);
    wifi_list[wifi_count - 1].data_rate = data_rate;
    wifi_list[wifi_count - 1].frequency = frequency;
    wifi_list[wifi_count - 1].signal_strength = signal_strength;
}

void print_wifi_data() {
    for (int i = 0; i < wifi_count; i++) {
        printf("SSID: %s\n", wifi_list[i].ssid);
        printf("BSSID: %s\n", wifi_list[i].bssid);
        printf("Data Rate: %d\n", wifi_list[i].data_rate);
        printf("Frequency: %d\n", wifi_list[i].frequency);
        printf("Signal Strength: %d\n\n", wifi_list[i].signal_strength);
    }
}

int main() {
    FILE *fp;
    char line[1024];
    char *token;
    struct wifi_data data;

    fp = popen("iwlist scan", "r");
    if (fp == NULL) {
        printf("Error: Unable to run iwlist scan command.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, "\t ");
        if (token!= NULL && strcmp(token, "Cell") == 0) {
            token = strtok(NULL, "\t ");
            strncpy(data.ssid, token, MAX_SSID_LEN);

            token = strtok(NULL, "\t ");
            strncpy(data.bssid, token, MAX_BSSID_LEN);

            token = strtok(NULL, "\t ");
            data.data_rate = atoi(token);

            token = strtok(NULL, "\t ");
            data.frequency = atoi(token);

            token = strtok(NULL, "\t ");
            data.signal_strength = atoi(token);

            add_wifi_data(data.ssid, data.bssid, data.data_rate, data.frequency, data.signal_strength);
        }
    }

    pclose(fp);
    print_wifi_data();

    return 0;
}