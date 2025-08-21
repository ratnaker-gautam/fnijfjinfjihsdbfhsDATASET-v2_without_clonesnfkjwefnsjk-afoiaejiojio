//Falcon2-11B DATASET v1.0 Category: Wireless Network Scanner ; Style: imaginative
#include <stdio.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

int main()
{
    struct sockaddr_in server;
    int sockfd;
    int portno = 12345;
    char buffer[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        return 1;
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(portno);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        printf("Error connecting\n");
        return 1;
    }

    printf("Connected to server\n");

    while (1) {
        bzero(buffer, 256);
        bzero(server.sin_zero, sizeof(server.sin_zero));
        if (send(sockfd, buffer, sizeof(buffer), 0) < 0) {
            printf("Error sending data\n");
            return 1;
        }

        bzero(buffer, 256);
        if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
            printf("Error receiving data\n");
            return 1;
        }

        printf("Received: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}