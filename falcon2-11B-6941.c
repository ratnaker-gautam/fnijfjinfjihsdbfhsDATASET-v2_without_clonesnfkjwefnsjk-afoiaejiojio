//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
    struct sockaddr_in serverAddr;
    int sockfd, valread;
    char buffer[1024];

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    if (bind(sockfd, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int clientSocket;

        if ((clientSocket = accept(sockfd, NULL, NULL)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        memset(buffer, 0, sizeof(buffer));
        valread = read(clientSocket, buffer, sizeof(buffer));

        if (valread <= 0) {
            close(clientSocket);
            continue;
        }

        printf("Received data: %s\n", buffer);
        send(clientSocket, "ACK", 3, 0);
        close(clientSocket);
    }

    return 0;
}