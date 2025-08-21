//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netdb.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define WIFI_SSID "WIFI_SSID"
#define WIFI_PASSWORD "WIFI_PASSWORD"
#define WIFI_AP_NAME "WIFI_AP_NAME"

int main() {
    int sock = -1;
    struct sockaddr_in server_addr;
    char data[MAX_DATA_SIZE];
    char wifi_ssid[64];
    char wifi_password[64];
    char wifi_ap_name[64];

    strcpy(wifi_ssid, WIFI_SSID);
    strcpy(wifi_password, WIFI_PASSWORD);
    strcpy(wifi_ap_name, WIFI_AP_NAME);

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to server\n");

    while (1) {
        memset(data, 0, MAX_DATA_SIZE);
        if (recv(sock, data, MAX_DATA_SIZE, 0) == -1) {
            printf("Error receiving data\n");
            exit(1);
        }

        if (strcmp(data, "WIFI_SSID") == 0) {
            printf("WIFI_SSID: %s\n", wifi_ssid);
        } else if (strcmp(data, "WIFI_PASSWORD") == 0) {
            printf("WIFI_PASSWORD: %s\n", wifi_password);
        } else if (strcmp(data, "WIFI_AP_NAME") == 0) {
            printf("WIFI_AP_NAME: %s\n", wifi_ap_name);
        } else if (strcmp(data, "SIGNAL_STRENGTH") == 0) {
            char signal_strength[10];
            memset(signal_strength, 0, 10);
            recv(sock, signal_strength, 10, 0);
            printf("SIGNAL_STRENGTH: %s\n", signal_strength);
        }
    }

    close(sock);
    return 0;
}