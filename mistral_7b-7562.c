//MISTRAL-7B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define MAX_NETWORKS 10
#define BUF_SIZE 1024
#define SIGNAL_FILE "/var/run/wpa_supplicant/wpa_supplicant.conf"

struct network {
    char ssid[32];
    int signal;
};

int main() {
    FILE *fp;
    char line[BUF_SIZE];
    int num_networks = 0;
    int total_signal = 0;
    struct network networks[MAX_NETWORKS];

    fp = popen("iwconfig wlan0 | grep ESSID | sed 's/^.*ESSID://g' | sed 's/\"//g'", "r");
    if (fp == NULL) {
        perror("popen");
        exit(1);
    }

    while (fgets(line, BUF_SIZE, fp) != NULL) {
        if (num_networks >= MAX_NETWORKS) {
            printf("Maximum number of networks reached\n");
            break;
        }

        strcpy(networks[num_networks].ssid, line);
        num_networks++;
    }

    pclose(fp);

    fp = fopen(SIGNAL_FILE, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    while (fgets(line, BUF_SIZE, fp) != NULL) {
        if (strstr(line, "ssid") != NULL) {
            int i;
            for (i = 0; i < num_networks; i++) {
                if (strcmp(line, networks[i].ssid) == 0) {
                    char signal_str[16];
                    sscanf(line, "%*s %s", signal_str);
                    networks[i].signal = atoi(signal_str);
                    total_signal += networks[i].signal;
                    break;
                }
            }
        }
    }

    fclose(fp);

    if (num_networks == 0) {
        printf("No Wi-Fi networks in range\n");
    } else {
        double avg_signal = (double)total_signal / num_networks;
        printf("Average signal strength: %.2f dBm\n", avg_signal);
    }

    return 0;
}