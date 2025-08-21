//Falcon2-11B DATASET v1.0 Category: Networking ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 50007

int main() {
    int sockfd, numBytes;
    struct sockaddr_in serv_addr;
    char buffer[256];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection to server successful!\n");
    fgets(buffer, sizeof(buffer), stdin);

    if (send(sockfd, buffer, strlen(buffer), 0) < 0) {
        perror("Send failed");
        exit(EXIT_FAILURE);
    }

    numBytes = recv(sockfd, buffer, sizeof(buffer), 0);

    if (numBytes < 0) {
        perror("Receive failed");
        exit(EXIT_FAILURE);
    }

    printf("Received from server: %s\n", buffer);

    close(sockfd);

    return 0;
}