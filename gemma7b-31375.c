//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main() {
    int sockfd, clientfd, serverfd;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr, client_addr;
    struct stat stat_buf;
    int port = 8080;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (sockfd == -1) {
        perror("Error creating socket");
        exit(1);
    }

    // Binding the socket to a port
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error binding socket");
        exit(1);
    }

    // Listening for client connections
    while (1) {
        clientfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (clientfd == -1) {
            perror("Error accepting client connection");
            continue;
        }

        // Handling client requests
        while (1) {
            // Receiving client request
            int bytes_received = recv(clientfd, buffer, BUFFER_SIZE, 0);
            if (bytes_received == -1) {
                perror("Error receiving client request");
                break;
            }

            // Checking if the request is for a file
            if (buffer[0] == 'G' && buffer[1] == 'O') {
                // Processing file request
                char file_name[256];
                FILE *file_ptr;

                // Getting the file name from the request
                file_name[0] = '\0';
                for (int i = 2; buffer[i] != '\0'; i++) {
                    file_name[i - 2] = buffer[i];
                }

                // Checking if the file exists
                if (stat(file_name, &stat_buf) == 0) {
                    // Sending file data
                    file_ptr = fopen(file_name, "rb");
                    int file_size = stat_buf.st_size;
                    send(clientfd, file_ptr, file_size, 0);
                    fclose(file_ptr);
                } else {
                    // Sending error message
                    send(clientfd, "Error: file not found", 20, 0);
                }
            } else {
                // Sending error message
                send(clientfd, "Error: invalid request", 20, 0);
            }

            // Closing client connection
            close(clientfd);
        }
    }

    // Closing server socket
    close(sockfd);

    return 0;
}