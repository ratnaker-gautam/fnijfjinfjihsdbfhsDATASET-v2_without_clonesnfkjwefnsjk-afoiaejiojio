//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define SERVER_ADDR "127.0.0.1"
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char send_buffer[BUFFER_SIZE];
    char recv_buffer[BUFFER_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sockfd);
        exit(1);
    }

    while (1) {
        printf("Enter message to send: ");
        fgets(send_buffer, BUFFER_SIZE, stdin);
        send(sockfd, send_buffer, strlen(send_buffer), 0);

        memset(recv_buffer, 0, BUFFER_SIZE);
        int bytes_received = recv(sockfd, recv_buffer, BUFFER_SIZE, 0);
        if (bytes_received <= 0) {
            printf("Error receiving message\n");
            close(sockfd);
            exit(1);
        }
        printf("Message received: %s\n", recv_buffer);
    }

    close(sockfd);
    return 0;
}