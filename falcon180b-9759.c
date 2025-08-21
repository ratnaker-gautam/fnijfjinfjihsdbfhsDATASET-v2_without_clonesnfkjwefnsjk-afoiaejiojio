//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char *data = "GET /speedtest HTTP/1.1\r\nHost: localhost\r\nConnection: close\r\n\r\n";
    char response[MAX_DATA_SIZE];
    int bytes_sent, bytes_received;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        exit(1);
    }

    bytes_sent = send(sock, data, strlen(data), 0);
    if (bytes_sent == -1) {
        printf("Error sending data\n");
        close(sock);
        exit(1);
    }

    bytes_received = recv(sock, response, MAX_DATA_SIZE, 0);
    if (bytes_received == -1) {
        printf("Error receiving data\n");
        close(sock);
        exit(1);
    }

    close(sock);

    printf("Response:\n%s\n", response);

    return 0;
}