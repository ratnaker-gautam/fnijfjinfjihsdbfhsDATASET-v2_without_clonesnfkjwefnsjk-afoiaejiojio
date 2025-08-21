//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define TRUE 1
#define FALSE 0
#define MAX 100
#define PORT 8888
#define BUF_SIZE 1024

typedef struct {
    char ip[16];
    int signal_strength;
} wifi_data;

void *get_wifi_data(void *arg) {
    char cmd[BUF_SIZE] = "iwconfig wlan0 | grep Quality | awk '{print $2}'";
    FILE *fp;
    char output[BUF_SIZE];
    wifi_data data;

    fp = popen(cmd, "r");
    if (fp == NULL) {
        printf("Error: Failed to execute command.\n");
        exit(1);
    }

    fgets(output, BUF_SIZE, fp);
    pclose(fp);

    data.signal_strength = atoi(output);
    strcpy(data.ip, "127.0.0.1");

    return (void *)&data;
}

int main() {
    int sock, newsock, len, numbytes;
    struct sockaddr_in server, client;
    wifi_data *data;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        len = sizeof(client);
        newsock = accept(sock, (struct sockaddr *)&client, (socklen_t*)&len);
        if (newsock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        data = get_wifi_data(NULL);

        send(newsock, (const char *)&data, sizeof(wifi_data), 0);
        close(newsock);
    }

    return 0;
}