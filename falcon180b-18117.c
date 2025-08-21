//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>
#include <termios.h>

#define BUF_SIZE 1024
#define MAX_SSID_LEN 32

typedef struct {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
} wifi_network;

int main() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Failed to create socket\n");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    int num_networks = 0;
    wifi_network networks[10];

    while (1) {
        char buf[BUF_SIZE];
        memset(buf, 0, BUF_SIZE);
        if (recvfrom(sock, buf, BUF_SIZE, 0, NULL, NULL) == -1) {
            printf("Failed to receive data\n");
            break;
        }

        char *line = strtok(buf, "\n");
        if (line == NULL) {
            continue;
        }

        if (strncmp(line, "Scan results:", 11) == 0) {
            line += 11;
            while ((line = strtok(NULL, "\n"))!= NULL) {
                if (num_networks >= 10) {
                    break;
                }

                wifi_network *network = &networks[num_networks];
                memset(network, 0, sizeof(wifi_network));

                char *ssid_start = strstr(line, "SSID:");
                if (ssid_start == NULL) {
                    continue;
                }
                ssid_start += 5;
                strncpy(network->ssid, ssid_start, MAX_SSID_LEN - 1);

                char *signal_start = strstr(line, "Signal strength=");
                if (signal_start == NULL) {
                    continue;
                }
                signal_start += 16;
                network->signal_strength = atoi(signal_start);

                num_networks++;
            }
        }
    }

    close(sock);

    printf("Found %d networks:\n", num_networks);
    for (int i = 0; i < num_networks; i++) {
        printf("%s (%d)\n", networks[i].ssid, networks[i].signal_strength);
    }

    return 0;
}