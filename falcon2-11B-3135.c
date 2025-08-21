//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

void handle_client(int sockfd, char *buffer, int len) {
    int n;
    char response[1024];

    while ((n = read(sockfd, buffer, len)) > 0) {
        printf("Received %d bytes from client: ", n);
        printf("%s", buffer);
        fflush(stdout);
    }

    printf("\n");

    if (strstr(buffer, "GET /hello HTTP/1.1\r\n\r\n")!= NULL) {
        snprintf(response, sizeof(response), "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello, World!</h1></body></html>\r\n");
        write(sockfd, response, strlen(response));
        close(sockfd);
    } else {
        snprintf(response, sizeof(response), "HTTP/1.1 404 Not Found\r\n\r\n<html><body><h1>404 Not Found</h1></body></html>\r\n");
        write(sockfd, response, strlen(response));
        close(sockfd);
    }
}

int main() {
    int sockfd, client_fd, valread;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[1024];
    int port = 8080;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        client_fd = accept(sockfd, (struct sockaddr *) &client_addr, &addrlen);
        if (client_fd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        handle_client(client_fd, buffer, sizeof(buffer));

        close(client_fd);
    }

    close(sockfd);
    return 0;
}