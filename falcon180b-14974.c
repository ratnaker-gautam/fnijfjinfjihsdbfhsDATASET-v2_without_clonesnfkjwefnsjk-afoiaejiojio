//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>
#include <time.h>

#define MAX_SSID_LEN 32
#define MAX_CLIENTS 10
#define MAX_CHANNELS 14

struct client {
    char mac[18];
    int signal;
    int channel;
};

struct ssid {
    char name[MAX_SSID_LEN];
    int channel;
};

void print_ssid(struct ssid *ssid) {
    printf("SSID: %s\n", ssid->name);
    printf("Channel: %d\n", ssid->channel);
}

void print_client(struct client *client) {
    printf("MAC: %s\n", client->mac);
    printf("Signal: %d\n", client->signal);
    printf("Channel: %d\n", client->channel);
}

int main(int argc, char *argv[]) {
    int sock, len;
    struct sockaddr_in server;
    char buffer[4096];
    char *token;
    int count = 0;
    int i, j;
    char mac[18];
    int signal;
    int channel;
    struct client clients[MAX_CLIENTS] = {{0}};
    struct ssid ssids[MAX_SSID_LEN] = {{0}};

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(2000);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect");
        exit(1);
    }

    while (1) {
        memset(buffer, 0, sizeof(buffer));
        if (recv(sock, buffer, sizeof(buffer), 0) <= 0) {
            break;
        }

        token = strtok(buffer, " ");
        while (token!= NULL) {
            if (strcmp(token, "SSID") == 0) {
                strcpy(ssids[count].name, strtok(NULL, " "));
                ssids[count].channel = atoi(strtok(NULL, " "));
                count++;
            } else if (strcmp(token, "CLIENT") == 0) {
                strcpy(clients[j].mac, strtok(NULL, " "));
                clients[j].signal = atoi(strtok(NULL, " "));
                clients[j].channel = atoi(strtok(NULL, " "));
                j++;
            }
            token = strtok(NULL, " ");
        }
    }

    close(sock);

    printf("Scan complete.\n");

    for (i = 0; i < count; i++) {
        print_ssid(&ssids[i]);
    }

    for (i = 0; i < j; i++) {
        print_client(&clients[i]);
    }

    return 0;
}