//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: irregular
// client.c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main(int argc, char *argv[]) {
    int sockfd, n;
    char buffer[256];
    struct sockaddr_in serv_addr;

    if (argc < 2) {
        printf("Usage: %s <ip address>\n", argv[0]);
        return 1;
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        printf("Error opening socket\n");
        return 1;
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);

    if (inet_pton(AF_INET, argv[1], &serv_addr.sin_addr) <= 0) {
        printf("Error converting IP address\n");
        return 1;
    }

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error connecting to server\n");
        return 1;
    }

    while (1) {
        printf("Enter message: ");
        fgets(buffer, 256, stdin);
        n = write(sockfd, buffer, strlen(buffer));
        if (n < 0) {
            printf("Error writing to socket\n");
            return 1;
        }
        n = read(sockfd, buffer, 256);
        if (n < 0) {
            printf("Error reading from socket\n");
            return 1;
        }
        printf("Server: %s\n", buffer);
    }

    return 0;
}