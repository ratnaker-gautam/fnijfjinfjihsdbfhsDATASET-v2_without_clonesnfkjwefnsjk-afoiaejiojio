//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>

#define PORT 80
#define BUFFER_SIZE 1024

void send_request(int sockfd, char *request) {
    ssize_t n;
    n = write(sockfd, request, strlen(request));
    if (n < 0) {
        perror("ERROR writing to socket");
        exit(EXIT_FAILURE);
    }
    printf("Sent request: %s\n", request);
}

void read_response(int sockfd, char *buffer, int length) {
    ssize_t n;
    int i = 0;

    while ((n = read(sockfd, buffer + i, length - i)) > 0) {
        i += n;
        buffer[i] = '\0';
        printf("Received: %s\n", buffer + i);
        bzero(buffer + i, BUFFER_SIZE - i);
    }

    if (i < length) {
        perror("ERROR reading from socket");
        exit(EXIT_FAILURE);
    }
}

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char *host = "www.example.com";
    char *path = "/path/to/resource";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    printf("Connecting to %s:%d...\n", host, PORT);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);

    if (inet_pton(AF_INET, host, &server_addr.sin_addr) <= 0) {
        perror("ERROR converting IP address to bytes");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR connecting to server");
        exit(EXIT_FAILURE);
    }

    char request[BUFFER_SIZE];
    snprintf(request, BUFFER_SIZE,
             "> AND SO IT BEGINS, HOLY SERVANT OF THE WEB, SEND YON QUEST:\r\n"
             "GET %s HTTP/1.1\r\n"
             "HOST: %s:\r\n"
             "USER-AGENT: Thy Medieval HTTP Client\r\n"
             "ACCEPT: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8\r\n"
             "Accept-Language: en-US,en;q=0.5\r\n"
             "Connection: keep-alive\r\n"
             "\r\n", path, host);

    send_request(sockfd, request);

    char buffer[BUFFER_SIZE];
    read_response(sockfd, buffer, BUFFER_SIZE);

    close(sockfd);

    printf("> AND SO IT ENDS, THY QUEST HAS BEEN COMPLETED.\r\n");

    return 0;
}