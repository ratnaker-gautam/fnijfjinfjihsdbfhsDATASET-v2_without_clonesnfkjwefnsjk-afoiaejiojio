//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct sockaddr_in serv_addr;
int sockfd;

void client_connect() {
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }
}

void client_send(char *msg) {
    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }
}

void client_recv() {
    char buffer[1024] = {0};
    if (recv(sockfd, buffer, 1024, 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }
    printf("Received from server: %s\n", buffer);
}

int main() {
    char msg[] = "Hello from client";
    client_connect();
    client_send(msg);
    client_recv();
    close(sockfd);
    return 0;
}