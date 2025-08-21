//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    int opt = 1;
    char buffer[1024];
    int addrlen = sizeof(server_addr);
    int bytes_received;
    int port = 8080;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // set options on socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        printf("Error setting SO_REUSEADDR\n");
        exit(1);
    }

    // connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr*)&server_addr, addrlen) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // send message to server
    strcpy(buffer, "Hello, world!");
    bytes_received = send(sockfd, buffer, strlen(buffer), 0);
    if (bytes_received == -1) {
        printf("Error sending message\n");
        exit(1);
    }

    // receive message from server
    memset(buffer, 0, sizeof(buffer));
    bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
    if (bytes_received == -1) {
        printf("Error receiving message\n");
        exit(1);
    }

    printf("Server responded with: %s\n", buffer);

    // close socket
    close(sockfd);

    return 0;
}