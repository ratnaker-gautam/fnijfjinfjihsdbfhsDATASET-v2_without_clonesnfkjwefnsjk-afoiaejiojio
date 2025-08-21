//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: protected
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 1234

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in serverAddr, clientAddr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        return 1;
    }

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) < 0) {
        perror("bind failed");
        return 1;
    }

    if (listen(sockfd, 3) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        socklen_t clientSize = sizeof(clientAddr);
        if ((n = accept(sockfd, (struct sockaddr *)&clientAddr, &clientSize)) < 0) {
            perror("accept");
            continue;
        }

        printf("Connected with %s:%d\n", inet_ntoa(clientAddr.sin_addr), ntohs(clientAddr.sin_port));

        char *msg = "Hello, welcome to the chat server!";
        send(sockfd, msg, strlen(msg), 0);

        while (1) {
            n = recv(sockfd, buffer, 1024, 0);
            if (n < 0) {
                perror("recv");
                continue;
            }

            printf("Received: %s\n", buffer);

            char *reply = "Thanks for joining the chat!";
            send(sockfd, reply, strlen(reply), 0);
        }

        close(sockfd);
        break;
    }

    return 0;
}