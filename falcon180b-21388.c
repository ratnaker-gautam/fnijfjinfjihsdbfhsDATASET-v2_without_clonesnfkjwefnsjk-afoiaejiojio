//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_IP "192.168.0.1"
#define SERVER_PORT 80
#define BUFFER_SIZE 1024

int main() {
    int socket_fd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int bytes_received;

    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &server_addr.sin_addr);

    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    char request[100];
    strcpy(request, "GET /speedtest.html HTTP/1.1\r\nHost: ");
    strcat(request, SERVER_IP);
    strcat(request, "\r\nConnection: close\r\n\r\n");

    send(socket_fd, request, strlen(request), 0);

    bytes_received = 0;
    while ((bytes_received < BUFFER_SIZE) && (bytes_received >= 0)) {
        bytes_received += recv(socket_fd, buffer + bytes_received, BUFFER_SIZE - bytes_received, 0);
    }

    buffer[bytes_received] = '\0';
    printf("Received response:\n%s", buffer);

    close(socket_fd);
    return 0;
}