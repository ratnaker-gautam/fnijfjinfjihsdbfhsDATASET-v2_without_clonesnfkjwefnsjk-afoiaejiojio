//Code Llama-13B DATASET v1.0 Category: Wireless Network Scanner ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 12345

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    socklen_t cli_len;
    char buffer[256];

    // Creating socket file descriptor
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    // Defining IP and port
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Binding socket
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listening to incoming connections
    listen(sockfd, 3);

    // Accepting incoming connections
    cli_len = sizeof(cli_addr);
    int new_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &cli_len);

    // Checking if connection was successful
    if (new_sockfd < 0) {
        perror("accept failed");
        exit(1);
    }

    // Receiving data from client
    recv(new_sockfd, buffer, 256, 0);

    // Printing received data
    printf("Received message: %s", buffer);

    // Closing socket
    close(new_sockfd);
    close(sockfd);

    return 0;
}