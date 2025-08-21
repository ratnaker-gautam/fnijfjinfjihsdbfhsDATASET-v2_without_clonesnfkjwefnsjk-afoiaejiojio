//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int server_fd, conn_fd, n;
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // Create a TCP socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        return 1;
    }

    // Bind the socket to a specific IP address and port
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8888);
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        // Accept a new connection
        conn_fd = accept(server_fd, (struct sockaddr *)&client_addr, (socklen_t*)&n);
        if (conn_fd < 0) {
            perror("accept");
            continue;
        }

        // Read data from the client
        n = read(conn_fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read");
            close(conn_fd);
            continue;
        }

        // Send a response to the client
        write(conn_fd, "Romeo: ", 7);
        write(conn_fd, buffer, n);
        write(conn_fd, "\n", 1);
        write(conn_fd, "Juliet: ", 8);
        write(conn_fd, buffer, n);
        write(conn_fd, "\n", 1);

        // Close the connection
        close(conn_fd);
    }

    close(server_fd);
    return 0;
}