//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd, ret;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    char message[BUFFER_SIZE];

    strcpy(message, "FROM: post-apocalyptic.survivor@example.com\r\n");
    strcat(message, "TO: world.gov@example.com\r\n");
    strcat(message, "SUBJECT: SOS\r\n");
    strcat(message, "BODY:\r\n");
    strcat(message, "We are the last survivors of the apocalypse. Please send help.\r\n");
    strcat(message, ".\r\n");

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(25);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    ret = connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr));
    if (ret == -1) {
        printf("Error connecting to server\n");
        return 2;
    }

    send(sockfd, message, strlen(message), 0);

    while (1) {
        memset(buffer, 0, BUFFER_SIZE);
        ret = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (ret == 0) {
            printf("Server disconnected\n");
            return 3;
        } else if (ret == -1) {
            printf("Error receiving data\n");
            return 4;
        }

        printf("Received: %s", buffer);
    }

    return 0;
}