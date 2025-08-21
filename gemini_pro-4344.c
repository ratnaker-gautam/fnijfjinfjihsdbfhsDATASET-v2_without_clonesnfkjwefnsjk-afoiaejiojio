//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8081 // Cyberpunk-style port

// Echo back the data received by the server
void handle_client(int client_fd) {
    char buffer[1024];
    while (1) {
        // Receive data from the client
        int nbytes = recv(client_fd, buffer, sizeof(buffer), 0);
        if (nbytes < 0) {
            perror("recv");
            break;
        } else if (nbytes == 0) { // Client has closed the connection
            printf("Client has closed the connection\n");
            break;
        }

        // Echo back the data to the client
        if (send(client_fd, buffer, nbytes, 0) < 0) {
            perror("send");
            break;
        }

        // Print the data received from the client
        printf("Received: %s\n", buffer);
    }
}

int main() {
    int server_fd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;

    // Create a socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket");
        exit(1);
    }

    // Set the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 5) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        // Accept an incoming connection
        client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_fd < 0) {
            perror("accept");
            continue;
        }

        // Handle the client in a separate thread
        printf("client_ip: %s, client_port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));
        handle_client(client_fd);
        close(client_fd);
    }

    close(server_fd);

    return 0;
}