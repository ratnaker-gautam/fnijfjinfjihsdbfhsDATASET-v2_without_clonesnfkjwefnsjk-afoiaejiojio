//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: active
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 80
#define ALLOWED_IP "192.168.1.100"

int main() {
    int server_fd, client_fd;
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server_addr, client_addr;
    char buffer[256];

    // Create a listening socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Bind the socket to the address and port
    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_fd = accept(server_fd, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Get the client IP address and port
        inet_pton(AF_INET, client_addr.sin_addr.s_addr, buffer);
        printf("Client IP: %s, Port: %d\n", buffer, ntohs(client_addr.sin_port));

        // Check if the client IP is allowed
        if (strcmp(buffer, ALLOWED_IP) != 0) {
            close(client_fd);
            printf("Drop incoming connection from %s\n", buffer);
            continue;
        }

        // Allow the connection and read data from the client
        read(client_fd, buffer, 256);
        printf("Received data from client: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_fd, message, strlen(message), 0);

        // Close the connection
        close(client_fd);
    }

    return 0;
}