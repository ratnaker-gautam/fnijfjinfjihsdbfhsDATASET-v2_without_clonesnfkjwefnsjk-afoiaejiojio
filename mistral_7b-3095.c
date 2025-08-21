//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Donald Knuth
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, new_sockfd, client_sockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];
    socklen_t client_len;
    int opt = 1;
    int str_len = 0;
    char *ack = "ACK\0";
    char *echo = "Your message echoed back to you.\0";

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the address and port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 3);

    printf("Waiting for incoming connections...\n");

    // Accept a connection request from a client
    if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receive a message from the client
    memset(buffer, '\0', BUFFER_SIZE);
    if ((str_len = recv(new_sockfd, buffer, BUFFER_SIZE, 0)) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }

    // Send an acknowledgment to the client
    send(new_sockfd, ack, strlen(ack), 0);

    // Echo the received message back to the client
    send(new_sockfd, echo, strlen(echo), 0);

    // Close the connection
    close(new_sockfd);
    close(sockfd);

    printf("Connection closed.\n");

    return EXIT_SUCCESS;
}