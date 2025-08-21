//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: synchronous
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, new_socket, portno, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Create a socket for communication
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket error");
        exit(1);
    }

    // Set up server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(80);

    // Bind the server socket to a port
    if (bind(server_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind error");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("listen error");
        exit(1);
    }

    // Accept a new connection
    portno = htons(80);
    while (1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(server_fd, (struct sockaddr *)&cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("accept error");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Read data from the client
        read(newsockfd, buffer, 256);
        printf("Received data from client: %s\n", buffer);

        // Send a response to the client
        send(newsockfd, "Thank you for connecting!\n", strlen("Thank you for connecting!\n"), 0);

        // Close the connection
        close(newsockfd);
    }

    close(server_fd);
    return 0;
}