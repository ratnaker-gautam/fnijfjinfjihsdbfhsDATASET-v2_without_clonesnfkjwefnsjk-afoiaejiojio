//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define PORT 1234

void* connect_to_server(int port, char* hostname) {
    int sockfd, valread;
    struct sockaddr_in serv_addr;
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char*) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
        perror("ERROR converting hostname to address");
        exit(1);
    }

    if (connect(sockfd, (struct sockaddr*) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR connecting to server");
        exit(1);
    }

    return sockfd;
}

int main() {
    int sockfd, valread, port;
    char buffer[1024];
    struct sockaddr_in serv_addr;
    socklen_t addr_len = sizeof(serv_addr);

    port = PORT;

    sockfd = connect_to_server(port, "localhost");
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    printf("Client connected to server.\n");

    while (1) {
        valread = read(sockfd, buffer, 1024);
        if (valread <= 0) {
            perror("ERROR reading from socket");
            exit(1);
        }
        printf("%s", buffer);
        send(sockfd, "ACK\n", 4, 0);
    }

    return 0;
}