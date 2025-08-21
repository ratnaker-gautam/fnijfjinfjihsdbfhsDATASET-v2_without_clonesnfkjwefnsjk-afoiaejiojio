//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <arpa/inet.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address and port
    struct sockaddr_in servaddr;
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8080);
    servaddr.sin_addr.s_addr = htonl(INADDR_ANY);
    int bind_result = bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr));
    if (bind_result == -1) {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    int listen_result = listen(sockfd, 5);
    if (listen_result == -1) {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Server is listening on port 8080...\n");

    // Accept an incoming connection
    struct sockaddr_in cliaddr;
    socklen_t len = sizeof(cliaddr);
    int connfd = accept(sockfd, (struct sockaddr *)&cliaddr, &len);
    if (connfd == -1) {
        perror("accept");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Connection accepted from %s:%d\n", inet_ntoa(cliaddr.sin_addr), ntohs(cliaddr.sin_port));

    // Receive data from the client
    char buffer[1024] = {0};
    int recv_result = recv(connfd, buffer, sizeof(buffer), 0);
    if (recv_result == -1) {
        perror("recv");
        close(sockfd);
        close(connfd);
        return EXIT_FAILURE;
    }

    printf("Received data from client: %s\n", buffer);

    // Send data to the client
    char *response = "Hello from the server!";
    int send_result = send(connfd, response, strlen(response), 0);
    if (send_result == -1) {
        perror("send");
        close(sockfd);
        close(connfd);
        return EXIT_FAILURE;
    }

    printf("Data sent to client.\n");

    // Close the connection
    close(connfd);
    close(sockfd);

    return EXIT_SUCCESS;
}