//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server;
    char *server_ip = "localhost";
    int port = 25;
    char buffer[1024];
    int bytes_sent, bytes_received;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, server_ip, &server.sin_addr);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to SMTP server\n");

    while (1) {
        printf("Enter command: ");
        fgets(buffer, sizeof(buffer), stdin);
        bytes_sent = send(sock, buffer, strlen(buffer), 0);
        if (bytes_sent == -1) {
            printf("Error sending command\n");
            exit(1);
        }

        memset(buffer, 0, sizeof(buffer));
        bytes_received = recv(sock, buffer, sizeof(buffer), 0);
        if (bytes_received == -1) {
            printf("Error receiving response\n");
            exit(1);
        }

        printf("Response: %s", buffer);
    }

    close(sock);
    return 0;
}