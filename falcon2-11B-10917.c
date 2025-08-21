//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_PACKET_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    struct sockaddr_in cliaddr;
    char buffer[MAX_PACKET_SIZE];
    int opt = 1;
    socklen_t clilen = sizeof(cliaddr);

    // Set up the server address structure
    bzero((char *)&servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(8000);

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(1);
    }

    // Enable the socket to receive packets
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(1);
    }

    // Bind the socket to the port
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) == -1) {
        perror("bind failed");
        exit(1);
    }

    // Start listening for connections
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(1);
    }

    while (1) {
        // Accept the connection
        sockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (sockfd == -1) {
            perror("accept");
            exit(1);
        }

        // Receive data from the client
        bzero(buffer, MAX_PACKET_SIZE);
        ssize_t len = recv(sockfd, buffer, MAX_PACKET_SIZE, 0);
        if (len < 0) {
            perror("recv");
            exit(1);
        }

        // Send data back to the client
        send(sockfd, buffer, len, 0);
        close(sockfd);
    }

    return 0;
}