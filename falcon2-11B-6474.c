//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

// Define constants
#define MAX_BUF_SIZE 4096
#define PORT 8080

int main(int argc, char *argv[]) {
    // Create a new socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Create an address structure
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the address structure
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    listen(sockfd, 5);

    printf("Listening for incoming connections...\n");

    // Accept the incoming connection
    struct sockaddr_in cli_addr;
    socklen_t clilen = sizeof(cli_addr);
    int cli_fd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);
    if (cli_fd < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    printf("Incoming connection accepted from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

    // Receive the data from the client
    char buffer[MAX_BUF_SIZE];
    int len = recv(cli_fd, buffer, MAX_BUF_SIZE, 0);
    if (len < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Received data from client: %s\n", buffer);

    // Send a response back to the client
    char response[] = "Hello, client!";
    len = send(cli_fd, response, strlen(response), 0);
    if (len < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    printf("Sent response back to client: %s\n", response);

    // Close the socket
    close(cli_fd);
    close(sockfd);

    return 0;
}