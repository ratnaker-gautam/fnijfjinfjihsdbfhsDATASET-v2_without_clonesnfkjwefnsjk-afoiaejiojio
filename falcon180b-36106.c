//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER_ADDR "localhost"
#define SERVER_PORT 25

#define BUFFER_SIZE 1024

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];
    int message_len;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(2);
    }

    printf("Connected to server\n");

    while (1) {
        printf("Enter message: ");
        fgets(message, BUFFER_SIZE, stdin);

        message_len = strlen(message);

        if (message_len < 5 || strcmp(message + message_len - 4, "\r\n\r\n")!= 0) {
            printf("Invalid message format\n");
        } else {
            send(sock, message, message_len, 0);
            memset(buffer, 0, BUFFER_SIZE);
            recv(sock, buffer, BUFFER_SIZE, 0);
            printf("Server response: %s\n", buffer);
        }
    }

    close(sock);
    return 0;
}