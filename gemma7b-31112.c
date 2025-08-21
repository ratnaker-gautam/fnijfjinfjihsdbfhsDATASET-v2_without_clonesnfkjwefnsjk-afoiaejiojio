//Gemma-7B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, clientlen, flag = 0;
    struct sockaddr_in serv_addr, client_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr));

    while (1) {
        clientlen = sizeof(client_addr);
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &clientlen);
        if (newsockfd < 0) {
            perror("Error accepting connection");
            continue;
        }

        char message[256];
        recv(newsockfd, message, 256, 0);

        if (strcmp(message, "forward") == 0) {
            flag = 1;
        } else if (strcmp(message, "backward") == 0) {
            flag = 2;
        } else if (strcmp(message, "left") == 0) {
            flag = 3;
        } else if (strcmp(message, "right") == 0) {
            flag = 4;
        } else if (strcmp(message, "stop") == 0) {
            flag = 0;
        }

        send(newsockfd, "OK", 2, 0);
        close(newsockfd);
    }

    return 0;
}