//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: recursive
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1000];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        return 1;
    }

    // Assign the socket to the local host and the given port number
    portno = 12345;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(portno);

    // Establish the connection
    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        return 1;
    }
    listen(sockfd, 3);

    printf("Waiting for a connection...\n");
    sockfd = accept(sockfd, NULL, NULL);

    while (1) {
        n = recv(sockfd, buffer, 1000, 0);
        if (n < 0) {
            perror("ERROR receiving");
            break;
        }
        printf("Received: %s\n", buffer);

        if (strcmp(buffer, "exit") == 0)
            break;

        send(sockfd, buffer, 1000, 0);
    }

    close(sockfd);
    return 0;
}