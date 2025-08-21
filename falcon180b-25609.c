//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX 65535
#define PORT_NUMBER 80

void scan(int sock, int port) {
    char buffer[1024];
    char *message = "GET / HTTP/1.1\r\nHost: www.google.com\r\nConnection: Close\r\n\r\n";
    int bytes_sent, bytes_received;
    bytes_sent = send(sock, message, strlen(message), 0);
    if (bytes_sent == -1) {
        printf("Error sending message\n");
        return;
    }
    bytes_received = recv(sock, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        printf("Error receiving message\n");
        return;
    }
    printf("Port %d is open\n", port);
}

int main() {
    int sock;
    struct sockaddr_in server;
    int port = PORT_NUMBER;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    for (int i = 0; i <= MAX; i++) {
        if (i == port)
            continue;
        scan(sock, i);
    }

    close(sock);
    return 0;
}