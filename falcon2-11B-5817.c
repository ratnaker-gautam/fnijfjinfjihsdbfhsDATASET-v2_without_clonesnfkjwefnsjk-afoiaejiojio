//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <fcntl.h>
#include <signal.h>

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Create a server address structure
    struct sockaddr_in serv_addr;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8888);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    // Accept incoming connections
    int client_fd;
    while ((client_fd = accept(sockfd, (struct sockaddr *) NULL, NULL)) > 0) {
        // Create a new thread to handle the client
        int childpid;
        if ((childpid = fork()) == 0) {
            // Child process
            close(sockfd);
            close(client_fd);

            // Read from client
            char buffer[1024];
            read(client_fd, buffer, sizeof(buffer));

            // Write to server
            write(sockfd, buffer, sizeof(buffer));

            // Write to client
            write(client_fd, "Server: ", 8);
            write(client_fd, buffer, sizeof(buffer));

            // Exit child process
            exit(0);
        } else if (childpid > 0) {
            // Parent process
            close(client_fd);
        } else {
            // Error
            perror("fork");
            exit(EXIT_FAILURE);
        }
    }

    // Close the socket
    close(sockfd);
    return 0;
}