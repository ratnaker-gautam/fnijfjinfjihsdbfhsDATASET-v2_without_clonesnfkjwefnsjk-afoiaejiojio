//Falcon2-11B DATASET v1.0 Category: Networking ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

void send_message(int sockfd, const char* message) {
    char buffer[1024];
    sprintf(buffer, "%s", message);

    int bytes_sent = send(sockfd, buffer, strlen(buffer), 0);
    if (bytes_sent < 0) {
        perror("send");
        exit(1);
    }
}

int main(int argc, char* argv[]) {
    int sockfd, portno;
    struct sockaddr_in serv_addr;
    int opt = 1;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    send_message(sockfd, "Hello, world!");

    char message[1024];
    bzero(message, sizeof(message));
    int num_bytes_received = recv(sockfd, message, sizeof(message) - 1, 0);
    if (num_bytes_received < 0) {
        perror("recv");
        exit(1);
    }

    printf("Received message: %s\n", message);

    close(sockfd);
    return 0;
}