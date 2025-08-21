//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: grateful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define SERVER_ADDRESS "localhost"
#define SERVER_PORT 110
#define USERNAME "username"
#define PASSWORD "password"

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char command[100];
    char response[100];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDRESS, &server_addr.sin_addr);

    connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("Connected to server\n");

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);

        if (strcasecmp(command, "QUIT") == 0) {
            break;
        }

        n = send(sockfd, command, strlen(command), 0);
        if (n == -1) {
            printf("Error sending command\n");
            exit(1);
        }

        memset(buffer, 0, sizeof(buffer));
        n = recv(sockfd, buffer, sizeof(buffer), 0);
        if (n == -1) {
            printf("Error receiving response\n");
            exit(1);
        }

        strcpy(response, buffer);
        printf("Response: %s\n", response);
    }

    close(sockfd);
    return 0;
}