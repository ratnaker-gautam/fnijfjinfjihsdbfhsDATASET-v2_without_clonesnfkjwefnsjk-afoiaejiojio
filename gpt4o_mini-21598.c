//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

typedef struct {
    char ip[INET_ADDRSTRLEN];
} ClientInfo;

ClientInfo allowed_ips[MAX_CLIENTS];
int authorized_count = 0;

// Function to add allowed IP
void add_allowed_ip(const char *ip) {
    if (authorized_count < MAX_CLIENTS) {
        strcpy(allowed_ips[authorized_count++].ip, ip);
        printf("Added to allowed IPs: %s\n", ip);
    } else {
        printf("Maximum allowed IPs reached.\n");
    }
}

// Function to check if the IP is allowed
int is_ip_allowed(const char *ip) {
    for (int i = 0; i < authorized_count; i++) {
        if (strcmp(allowed_ips[i].ip, ip) == 0) {
            return 1; // IP is allowed
        }
    }
    return 0; // IP is not allowed
}

// Function for client communication
void handle_client(int sock) {
    char buffer[BUFFER_SIZE];
    char client_ip[INET_ADDRSTRLEN];

    struct sockaddr_in addr;
    socklen_t addr_len = sizeof(addr);
    getpeername(sock, (struct sockaddr *)&addr, &addr_len);
    inet_ntop(AF_INET, &addr.sin_addr, client_ip, sizeof(client_ip));

    // Check if the IP is allowed
    if (!is_ip_allowed(client_ip)) {
        printf("Connection attempt from blocked IP: %s\n", client_ip);
        close(sock);
        return;
    }

    // Accept the connection
    printf("Connection established with allowed IP: %s\n", client_ip);
    int bytes_read = read(sock, buffer, sizeof(buffer));
    if (bytes_read > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the buffer
        printf("Received: %s from %s\n", buffer, client_ip);
    }
    close(sock);
}

// Setup server
void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    // Attach socket to the port
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    
    // Define the server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall server running, waiting for connections...\n");

    while (1) {
        // Accept incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen))<0) {
            perror("Accept failed");
            continue;
        }
        handle_client(new_socket);
    }

    close(server_fd);
}

// Main function
int main() {
    // Initial allowed IPs
    add_allowed_ip("192.168.1.10");
    add_allowed_ip("192.168.1.20");
    add_allowed_ip("127.0.0.1");

    // Start the server
    start_server();
    return 0;
}