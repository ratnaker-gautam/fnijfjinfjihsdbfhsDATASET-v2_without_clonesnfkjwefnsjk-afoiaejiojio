//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, valread;
    struct sockaddr_in serv_addr;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    if (listen(sockfd, 3) < 0) {
        perror("Error on listen");
        exit(1);
    }

    while (1) {
        sockfd = accept(sockfd, (struct sockaddr *)NULL, NULL);
        if (sockfd < 0) {
            perror("Error on accept");
            exit(1);
        }

        printf("Connected to client\n");

        while ((valread = recv(sockfd, buffer, sizeof(buffer), 0)) > 0) {
            printf("Received: %s\n", buffer);
            send(sockfd, "Message sent", 12, 0);
        }

        close(sockfd);
    }

    return 0;
}