//Code Llama-13B DATASET v1.0 Category: Building a HTTP Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sock;
    struct sockaddr_in server;
    char buffer[1024];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(80);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("Connect");
        exit(1);
    }

    printf("Connected to server\n");

    strcpy(buffer, "GET / HTTP/1.1\r\n");
    strcat(buffer, "Host: 127.0.0.1\r\n");
    strcat(buffer, "Connection: close\r\n");
    strcat(buffer, "\r\n");

    if (send(sock, buffer, strlen(buffer), 0) < 0) {
        perror("Send");
        exit(1);
    }

    while (1) {
        int bytes_recv = recv(sock, buffer, 1024, 0);
        if (bytes_recv < 0) {
            perror("Recv");
            exit(1);
        }

        if (bytes_recv == 0) {
            break;
        }

        printf("%.*s", bytes_recv, buffer);
    }

    close(sock);

    return 0;
}