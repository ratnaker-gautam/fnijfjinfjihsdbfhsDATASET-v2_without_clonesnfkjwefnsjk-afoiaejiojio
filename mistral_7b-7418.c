//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <time.h>

#define BUFFER_SIZE 1024
#define PORT_START 1024
#define PORT_END 65535

int main() {
    int sockfd, new_sockfd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t server_len, client_len;
    char buffer[BUFFER_SIZE];
    int port, status;

    // Initialize socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(0);

    // Bind the socket to an address and port
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 10);

    printf("\nRomantic Port Scanner\n");
    printf("----------------------\n");

    for (port = PORT_START; port <= PORT_END; port++) {
        // Create a new socket for each connection attempt
        if ((new_sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
            perror("socket");
            continue;
        }

        // Set up the address structure for the target machine
        memset(&client_addr, 0, sizeof(client_addr));
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(port);
        inet_aton("127.0.0.1", &client_addr.sin_addr);

        // Attempt connection to the target port
        if (connect(new_sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            close(new_sockfd);
            continue;
        }

        // Send a romantic message to the target port
        snprintf(buffer, sizeof(buffer), "Love letter from port %d to port %d\n", PORT_START, port);
        send(new_sockfd, buffer, strlen(buffer), 0);

        // Receive a response from the target port
        status = recv(new_sockfd, buffer, BUFFER_SIZE, 0);

        // Display the response if any
        if (status > 0) {
            printf("Port %d: %s\n", port, buffer);
        }

        close(new_sockfd);
        sleep(1);
    }

    // Close the listening socket
    close(sockfd);

    return EXIT_SUCCESS;
}