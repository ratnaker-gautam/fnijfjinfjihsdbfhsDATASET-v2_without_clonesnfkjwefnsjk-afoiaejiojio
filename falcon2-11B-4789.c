//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: light-weight
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        return 1;
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    listen(sockfd, 5);
    portno = htons(serv_addr.sin_port);

    while (1) {
        printf("Waiting for a connection...\n");
        sockfd = accept(sockfd, (struct sockaddr *)&serv_addr, (socklen_t *)&n);
        if (sockfd < 0) {
            perror("accept failed");
            continue;
        }

        printf("Connection established with %s\n", inet_ntoa(serv_addr.sin_addr));
        while (1) {
            bzero(buffer, 256);
            n = recv(sockfd, buffer, 255, 0);
            if (n < 0) {
                perror("recv failed");
                continue;
            }
            if (n == 0)
                break;
            printf("Received: %s\n", buffer);
            n = send(sockfd, buffer, n, 0);
            if (n < 0) {
                perror("send failed");
                break;
            }
            printf("Sent: %s\n", buffer);
        }
        printf("Connection closed by %s\n", inet_ntoa(serv_addr.sin_addr));
        close(sockfd);
        break;
    }

    return 0;
}