//Falcon2-11B DATASET v1.0 Category: Network Packet Monitoring ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_PACKET_SIZE 1000

void handle_client(int sockfd) {
    char buffer[MAX_PACKET_SIZE];
    while (1) {
        if (read(sockfd, buffer, MAX_PACKET_SIZE) <= 0) {
            printf("Error reading from client\n");
            break;
        }
        printf("Received packet: %s\n", buffer);
    }
}

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error on binding");
        exit(1);
    }

    if (listen(sockfd, 3) < 0) {
        perror("Error on listen");
        exit(1);
    }

    new_sockfd = accept(sockfd, NULL, NULL);
    if (new_sockfd < 0) {
        perror("Error on accept");
        exit(1);
    }

    handle_client(new_sockfd);

    close(new_sockfd);
    close(sockfd);

    return 0;
}