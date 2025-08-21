//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENT_LEN 100

struct client_info {
    char name[MAX_CLIENT_LEN];
    char address[INET_ADDRSTRLEN];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    int client_fd;
    char buffer[1024];

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind server socket to address and port
    bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // Listen for incoming connections
    listen(sock, 3);

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        client_fd = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        // Get client address and name
        inet_ntop(AF_INET, &client_addr.sin_addr, buffer, sizeof(buffer));
        printf("New client connection from %s\n", buffer);

        // Welcome message
        send(client_fd, "Welcome, brave knight! What is thy bidding?\n", 30, 0);

        // Read client message
        recv(client_fd, buffer, 1024, 0);

        // Check if client is a known knight
        if (strstr(buffer, "Sir Reginald")) {
            // Allow access
            send(client_fd, "Hail, Sir Reginald! Thou art a true knight of the realm. What dost thou seek?\n", 30, 0);
        } else {
            // Deny access
            send(client_fd, "Begone, varlet! Thou dost not possess the proper credentials to enter the kingdom.\n", 30, 0);
            close(client_fd);
        }
    }

    return 0;
}