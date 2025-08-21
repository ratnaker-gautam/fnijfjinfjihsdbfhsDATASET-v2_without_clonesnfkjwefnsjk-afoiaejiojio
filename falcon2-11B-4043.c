//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 512
#define SERVER_IP "www.google.com"

int main() {
    struct sockaddr_in server_address;
    int server_sockfd, port, n;
    char buffer[BUFFER_SIZE];

    if ((server_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(80);
    server_address.sin_addr.s_addr = inet_addr(SERVER_IP);

    if (connect(server_sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("ERROR connecting to server");
        exit(1);
    }

    while (1) {
        sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", SERVER_IP);
        n = send(server_sockfd, buffer, strlen(buffer), 0);
        if (n < 0) {
            perror("ERROR sending request");
            exit(1);
        }

        while (1) {
            n = recv(server_sockfd, buffer, BUFFER_SIZE, 0);
            if (n < 0) {
                perror("ERROR receiving response");
                exit(1);
            } else if (n == 0) {
                printf("Server closed connection\n");
                exit(1);
            } else {
                printf("%s", buffer);
            }
        }
    }

    return 0;
}