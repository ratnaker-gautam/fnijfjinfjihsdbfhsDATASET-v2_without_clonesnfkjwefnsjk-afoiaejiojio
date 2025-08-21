//Falcon-180B DATASET v1.0 Category: Internet Speed Test Application ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define SERVER "speedtest.net"
#define PORT 80
#define BUFFER_SIZE 1024

int main() {
    int sockfd, n;
    struct sockaddr_in serv_addr;
    char send_data[BUFFER_SIZE];
    char recv_data[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    sprintf(send_data, "GET / HTTP/1.1\r\nHost: %s\r\nConnection: close\r\n\r\n", SERVER);
    n = send(sockfd, send_data, strlen(send_data), 0);
    if (n < 0) {
        printf("Error sending data\n");
        exit(1);
    }

    n = recv(sockfd, recv_data, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Error receiving data\n");
        exit(1);
    }

    printf("Received data:\n%s\n", recv_data);

    close(sockfd);
    return 0;
}