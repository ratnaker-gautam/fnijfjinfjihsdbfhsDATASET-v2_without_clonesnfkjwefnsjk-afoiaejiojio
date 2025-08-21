//Falcon2-11B DATASET v1.0 Category: Socket programming ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(1234);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    printf("Waiting for a connection...\n");
    if ((n = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &serv_addr)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Connection established.\n");

    for (;;) {
        bzero(buffer, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read failed");
            break;
        }

        buffer[n] = '\0';
        printf("Received: %s\n", buffer);

        printf("Enter your message: ");
        bzero(buffer, sizeof(buffer));
        scanf("%s", buffer);

        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            perror("write failed");
            break;
        }

        printf("Sent: %s\n", buffer);
    }

    close(sockfd);
    return 0;
}