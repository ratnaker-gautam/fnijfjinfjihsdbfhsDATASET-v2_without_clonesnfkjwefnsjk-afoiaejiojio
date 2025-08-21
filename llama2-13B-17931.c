//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

int main() {
    int sock = 0, port = 0;
    struct sockaddr_in server_addr;
    char host_buf[MAX_HOST_LEN];

    // Create a socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(0); // Any port
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    // Print the server's port number
    port = ntohs(server_addr.sin_port);
    printf("Server listening on port %d\n", port);

    // Scan for open ports on the server
    for (int i = 1; i <= PORT_RANGE; i++) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_fd = 0;

        // Set up the client address structure
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(i);
        inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

        // Connect to the server
        if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
            perror("Connection failed");
            continue;
        }

        // Check if the port is open
        if (recv(sock, NULL, 0, 0) > 0) {
            printf("Port %d is open\n", i);
        } else {
            printf("Port %d is closed\n", i);
        }

        // Close the client connection
        close(sock);
    }

    // Close the server connection
    close(sock);

    return 0;
}