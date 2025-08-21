//Code Llama-13B DATASET v1.0 Category: Networking ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_BUFFER_SIZE];
    int n;

    // create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(3000);

    // bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    // accept incoming connections
    new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);
    if (new_fd < 0) {
        perror("accept");
        exit(1);
    }

    // receive data from the client
    memset(buffer, 0, MAX_BUFFER_SIZE);
    n = recv(new_fd, buffer, MAX_BUFFER_SIZE, 0);
    if (n < 0) {
        perror("recv");
        exit(1);
    }

    // print the received data
    printf("Received data: %s\n", buffer);

    // send data back to the client
    n = send(new_fd, buffer, strlen(buffer), 0);
    if (n < 0) {
        perror("send");
        exit(1);
    }

    // close the socket
    close(sockfd);
    close(new_fd);

    return 0;
}