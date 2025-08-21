//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr;
    struct sockaddr_in client_addr;
    socklen_t addr_size = sizeof(client_addr);
    char *message;
    int message_len;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error: Failed to create socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error: Failed to bind socket\n");
        exit(1);
    }

    listen(sockfd, 5);

    printf("Server started on port %d\n", PORT);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, &addr_size);
        if (newsockfd < 0) {
            printf("Error: Failed to accept connection\n");
            exit(1);
        }

        message = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
        message_len = strlen(message);
        send(newsockfd, message, message_len, 0);
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}