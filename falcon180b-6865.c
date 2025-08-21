//Falcon-180B DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define PORT 8080

void error_handling(char *message) {
    perror(message);
    exit(EXIT_FAILURE);
}

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, addrlen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];
    int opt = 1;
    char *ip_address = "127.0.0.1";
    char *port_number = "8080";

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        error_handling("socket failed");
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        error_handling("setsockopt");
    }

    // Initialize server address structure
    memset(&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(ip_address);
    serv_addr.sin_port = htons(atoi(port_number));

    // Bind the socket to an address and port
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error_handling("bind failed");
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        error_handling("listen");
    }

    while (1) {
        // Accept a new connection
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen)) < 0) {
            error_handling("accept");
        }

        // Send welcome message to client
        send(newsockfd, "Welcome to the server!\n", strlen("Welcome to the server!"), 0);

        // Receive message from client
        memset(buffer, '\0', BUFFER_SIZE);
        if ((recv(newsockfd, buffer, BUFFER_SIZE, 0)) == 0) {
            error_handling("recv");
        }

        // Print received message
        printf("Received message: %s\n", buffer);

        // Close connection
        close(newsockfd);
    }

    return 0;
}