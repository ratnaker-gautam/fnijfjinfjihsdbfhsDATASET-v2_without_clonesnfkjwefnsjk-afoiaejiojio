//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: authentic
// Chat server example program
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8000
#define MAX_CONNECTIONS 5
#define MAX_BUFFER_SIZE 256

int main(int argc, char *argv[]) {
    // Create a socket
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Bind the socket to a port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(1);
    }

    // Create a new thread for each incoming connection
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }

        printf("New connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[MAX_BUFFER_SIZE];
        while (1) {
            memset(buffer, 0, MAX_BUFFER_SIZE);
            int bytes_read = read(client_fd, buffer, MAX_BUFFER_SIZE);
            if (bytes_read < 0) {
                perror("read");
                exit(1);
            } else if (bytes_read == 0) {
                break;
            }

            printf("Received message from client: %s\n", buffer);
            memset(buffer, 0, MAX_BUFFER_SIZE);
            printf("Enter message to send to client: ");
            fgets(buffer, MAX_BUFFER_SIZE, stdin);
            write(client_fd, buffer, strlen(buffer));
        }

        printf("Closing connection with client\n");
        close(client_fd);
    }

    return 0;
}