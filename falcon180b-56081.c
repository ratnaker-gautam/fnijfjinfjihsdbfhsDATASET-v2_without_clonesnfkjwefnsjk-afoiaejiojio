//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/time.h>

#define MAX_SIZE 100
#define INTERVAL 2

struct wifi_data {
    char iface[MAX_SIZE];
    int32_t signal_strength;
};

void get_wifi_data(struct wifi_data *wifi_data) {
    char buffer[MAX_SIZE];
    FILE *fp;
    fp = popen("iwconfig", "r");
    if (fp == NULL) {
        printf("Error: Failed to run command.\n");
        exit(EXIT_FAILURE);
    }
    while (fgets(buffer, MAX_SIZE, fp)!= NULL) {
        if (strstr(buffer, "Signal level")!= NULL) {
            sscanf(buffer, " %*s %*s %*s %*s %*s %d", &wifi_data->signal_strength);
        } else if (strstr(buffer, "wlan")!= NULL) {
            sscanf(buffer, " %s", wifi_data->iface);
        }
    }
    pclose(fp);
}

void print_wifi_data(struct wifi_data *wifi_data) {
    printf("Interface: %s\n", wifi_data->iface);
    printf("Signal strength: %d\n", wifi_data->signal_strength);
}

int main(int argc, char *argv[]) {
    struct wifi_data wifi_data;
    while (1) {
        get_wifi_data(&wifi_data);
        print_wifi_data(&wifi_data);
        sleep(INTERVAL);
    }
    return 0;
}