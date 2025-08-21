//Falcon-180B DATASET v1.0 Category: Client Server Application ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5
#define BUF_SIZE 1024

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE];

    // Create socket
    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        perror("socket failed");
        exit(1);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket to address
    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind failed");
        exit(1);
    }

    // Listen for connections
    if (listen(listen_fd, BACKLOG) == -1) {
        perror("listen failed");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    // Accept connections and handle requests
    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (conn_fd == -1) {
            perror("accept failed");
            continue;
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Handle request
        while (1) {
            memset(buffer, 0, BUF_SIZE);
            ssize_t bytes_received = recv(conn_fd, buffer, BUF_SIZE, 0);

            if (bytes_received <= 0) {
                if (bytes_received == 0) {
                    printf("Client disconnected\n");
                } else {
                    perror("recv failed");
                }
                break;
            }

            printf("Received message: %s\n", buffer);

            // Send response
            ssize_t bytes_sent = send(conn_fd, "ACK", strlen("ACK"), 0);
            if (bytes_sent == -1) {
                perror("send failed");
                break;
            }
        }

        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}