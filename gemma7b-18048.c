//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netdb.h>

#define MAX_BUFFER_SIZE 1024

typedef struct ProxyClient {
    int sockfd;
    struct sockaddr_in client_addr;
    char buffer[MAX_BUFFER_SIZE];
} ProxyClient;

int main() {
    int listen_fd, client_fd;
    struct sockaddr_in listen_addr, client_addr;
    char proxy_ip[] = "127.0.0.1";
    int proxy_port = 8888;

    // Create a listening socket
    listen_fd = socket(AF_INET, SOCK_STREAM, htons(80));
    if (listen_fd == -1) {
        perror("Error creating listening socket");
        exit(1);
    }

    // Bind the listening socket to the specified port
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(proxy_port);
    if (bind(listen_fd, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) == -1) {
        perror("Error binding listening socket");
        exit(1);
    }

    // Listen for client connections
    while (1) {
        // Accept a client connection
        client_fd = accept(listen_fd, (struct sockaddr *)&client_addr, NULL);
        if (client_fd == -1) {
            perror("Error accepting client connection");
            continue;
        }

        // Create a proxy client structure
        ProxyClient proxy_client;
        proxy_client.sockfd = client_fd;
        proxy_client.client_addr = client_addr;
        strcpy(proxy_client.buffer, "");

        // Proxy client loop
        while (1) {
            // Read data from the client
            int bytes_read = read(client_fd, proxy_client.buffer, MAX_BUFFER_SIZE);
            if (bytes_read == -1) {
                perror("Error reading from client");
                break;
            }

            // Check if the client has sent an end-of-file signal
            if (bytes_read == 0) {
                break;
            }

            // Write data to the server
            int bytes_written = write(proxy_client.sockfd, proxy_client.buffer, bytes_read);
            if (bytes_written == -1) {
                perror("Error writing to server");
                break;
            }

            // Update the proxy client's buffer
            strcpy(proxy_client.buffer, "");
        }

        // Close the client connection
        close(client_fd);
    }

    return 0;
}