//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define PORT 8080

struct sockaddr_in server;

void init_socket(int *sockfd) {
    if ((*sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() failed");
        exit(1);
    }
}

void bind_socket(int sockfd, const char *ip_addr, int port) {
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr(ip_addr);
    server.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind() failed");
        exit(1);
    }
}

void recv_data(int sockfd) {
    char buffer[1024];
    int nbytes = recv(sockfd, buffer, sizeof(buffer), 0);

    if (nbytes < 0) {
        perror("recv() failed");
        exit(1);
    }

    printf("Received %d bytes: %s\n", nbytes, buffer);
}

void send_data(int sockfd, const char *data) {
    int nbytes = send(sockfd, data, strlen(data), 0);

    if (nbytes < 0) {
        perror("send() failed");
        exit(1);
    }

    printf("Sent %d bytes\n", nbytes);
}

void print_data(int sockfd, const char *data) {
    send_data(sockfd, data);
    recv_data(sockfd);
}

int main(int argc, char *argv[]) {
    int sockfd;

    init_socket(&sockfd);
    bind_socket(sockfd, argv[1], PORT);

    print_data(sockfd, "Hello, world!");

    close(sockfd);

    return 0;
}