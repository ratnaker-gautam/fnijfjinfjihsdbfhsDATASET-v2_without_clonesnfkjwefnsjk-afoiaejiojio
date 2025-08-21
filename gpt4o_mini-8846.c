//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/in.h>

#define PORT 8080
#define ALLOW_LIST_SIZE 5
#define BLOCK_LIST_SIZE 5

const char *allowed_ips[ALLOW_LIST_SIZE] = {
    "192.168.1.1",
    "192.168.1.2",
    "192.168.1.3",
    "10.0.0.1",
    "172.16.0.1"
};

const char *blocked_ips[BLOCK_LIST_SIZE] = {
    "192.168.1.100",
    "10.0.0.50",
    "172.16.0.200",
    "192.168.1.200",
    "172.16.10.10"
};

int ip_in_list(const char *ip, const char *list[], int size) {
    for (int i = 0; i < size; i++) {
        if (strcmp(ip, list[i]) == 0) {
            return 1; // IP found in the list
        }
    }
    return 0; // IP not found
}

void handle_connection(int client_socket, struct sockaddr_in client_addr) {
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

    if (ip_in_list(client_ip, blocked_ips, BLOCK_LIST_SIZE)) {
        printf("Connection attempt from blocked IP: %s\n", client_ip);
        close(client_socket); // Block the connection
        return;
    }

    if (!ip_in_list(client_ip, allowed_ips, ALLOW_LIST_SIZE)) {
        printf("Connection attempt from unrecognized IP: %s - denying access\n", client_ip);
        close(client_socket); // Deny access for unrecognized IPs
        return;
    }

    printf("Connection established with allowed IP: %s\n", client_ip);
    // Here, you can add code to handle the allowed connection...
    // For demonstration, we'll just send a welcome message and close
    const char *message = "Welcome to the firewall protected server!\n";
    send(client_socket, message, strlen(message), 0);
    close(client_socket); // Close the connection after communication
}

int main() {
    int server_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_size = sizeof(client_addr);

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket");
        return EXIT_FAILURE;
    }

    // Set up server address struct
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Accept connections on any interface
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(server_socket, 10) < 0) {
        perror("Listen failed");
        close(server_socket);
        return EXIT_FAILURE;
    }

    printf("Firewall server is running on port %d...\n", PORT);

    while (1) {
        // Accept a connection
        int client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_size);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue; // Continue to the next loop iteration
        }

        // Handle the accepted connection
        handle_connection(client_socket, client_addr);
    }

    // Cleanup
    close(server_socket);
    return EXIT_SUCCESS;
}