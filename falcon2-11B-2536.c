//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>

int main() {
    int listen_fd, conn_fd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;

    // Initialize socket structure
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Create socket
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(listen_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind the socket
    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(listen_fd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port 8080\n");

    while (1) {
        // Accept the connection
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, (socklen_t*)&portno)) == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connected by %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Read from the client
        char buffer[1024];
        if (read(conn_fd, buffer, 1024) == -1) {
            perror("read");
            exit(EXIT_FAILURE);
        }

        printf("Received: %s\n", buffer);

        // Send response to the client
        if (write(conn_fd, "Hello from server!", 17) == -1) {
            perror("write");
            exit(EXIT_FAILURE);
        }

        // Close the connection
        close(conn_fd);
    }

    return 0;
}