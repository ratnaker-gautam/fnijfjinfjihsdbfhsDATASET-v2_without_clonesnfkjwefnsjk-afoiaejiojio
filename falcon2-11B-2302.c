//Falcon2-11B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[256];

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8888);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    if ((n = accept(sockfd, (struct sockaddr *)&serv_addr, (socklen_t*)&serv_addr)) == -1) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        bzero(buffer, sizeof(buffer));

        n = read(sockfd, buffer, sizeof(buffer) - 1);
        buffer[n] = '\0';

        if (strcmp(buffer, "hello") == 0) {
            printf("world\n");
        } else if (strcmp(buffer, "exit") == 0) {
            break;
        } else {
            printf("Unknown command\n");
        }
    }

    close(sockfd);
    return 0;
}