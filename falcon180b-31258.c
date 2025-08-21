//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 25
#define BUFFER_SIZE 1024

int main(void) {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(buffer, BUFFER_SIZE, stdin);
        n = strlen(buffer);

        if (send(sock, buffer, n, 0) == -1) {
            printf("Error sending message\n");
            close(sock);
            return 1;
        }

        memset(buffer, 0, BUFFER_SIZE);
        n = 0;

        while ((n = recv(sock, buffer + n, BUFFER_SIZE - n, 0)) > 0) {
            printf("%s", buffer);
        }

        if (n == 0 || n == -1) {
            printf("\nDisconnected from server\n");
            close(sock);
            return 1;
        }
    }

    return 0;
}