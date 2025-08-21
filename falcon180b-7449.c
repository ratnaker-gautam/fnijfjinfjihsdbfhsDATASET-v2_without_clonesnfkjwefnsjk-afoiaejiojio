//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 3) {
        printf("Usage: %s <SSID> <password>\n", argv[0]);
        return 1;
    }

    char *ssid = argv[1];
    char *password = argv[2];

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1812);
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        return 1;
    }

    char buffer[BUFFER_SIZE];
    snprintf(buffer, BUFFER_SIZE, "GET / HTTP/1.1\r\nHost: %s\r\n", ssid);
    sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char response[BUFFER_SIZE];
    int len = recv(sock, response, BUFFER_SIZE, 0);
    if (len <= 0) {
        perror("recv");
        return 1;
    }

    char *token = strtok(response, "\r\n");
    while (token!= NULL) {
        if (strstr(token, "Signal Strength")!= NULL) {
            printf("Wi-Fi Signal Strength: %s\n", strstr(token, "Signal Strength:") + 16);
        }
        token = strtok(NULL, "\r\n");
    }

    close(sock);
    return 0;
}