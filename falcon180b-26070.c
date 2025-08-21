//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>

#define PORT 21
#define BUFFER_SIZE 1024

void main() {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    char *username = "anonymous";
    char *password = "anonymous@example.com";
    char *command = "LIST";

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if(sock == -1) {
        printf("Error creating socket.\n");
        exit(1);
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, "ftp.example.com", &server.sin_addr);

    if(connect(sock, (struct sockaddr*)&server, sizeof(server)) == -1) {
        printf("Error connecting to server.\n");
        exit(1);
    }

    printf("Connected to server.\n");

    send(sock, username, strlen(username), 0);
    send(sock, password, strlen(password), 0);

    while(1) {
        memset(buffer, 0, BUFFER_SIZE);
        if(recv(sock, buffer, BUFFER_SIZE, 0) == 0) {
            printf("Disconnected from server.\n");
            exit(0);
        }
        printf("%s", buffer);

        if(strcmp(buffer, "220") == 0) {
            send(sock, command, strlen(command), 0);
        }
    }

    close(sock);
}