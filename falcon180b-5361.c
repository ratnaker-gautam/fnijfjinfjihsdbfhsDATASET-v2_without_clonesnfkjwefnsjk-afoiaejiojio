//Falcon-180B DATASET v1.0 Category: Building a FTP Client ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define PORT 21
#define SERVER "localhost"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char *username = "anonymous";
    char *password = "anonymous@example.com";
    char *command = "LIST";

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    printf("Connected to %s:%d\n", SERVER, PORT);

    send(sock, username, strlen(username), 0);
    send(sock, password, strlen(password), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);

        if (recv(sock, buffer, BUFFER_SIZE, 0) <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("%s", buffer);

        if (strcmp(buffer, "220") == 0) {
            break;
        }
    }

    send(sock, command, strlen(command), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);

        if (recv(sock, buffer, BUFFER_SIZE, 0) <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("%s", buffer);

        if (strstr(buffer, "226")!= NULL) {
            break;
        }
    }

    close(sock);

    return 0;
}