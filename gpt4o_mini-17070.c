//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define ALLOWED_IPS 3

const char *allowed_ips[ALLOWED_IPS] = {
    "192.168.1.2",
    "192.168.1.3",
    "192.168.1.4"
};

int is_ip_allowed(const char *ip) {
    for (int i = 0; i < ALLOWED_IPS; i++) {
        if (strcmp(ip, allowed_ips[i]) == 0)
            return 1; // IP is allowed
    }
    return 0; // IP is not allowed
}

void handle_client(int client_socket, struct sockaddr_in *client_addr) {
    char ip_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &(client_addr->sin_addr), ip_str, INET_ADDRSTRLEN);
    
    printf("Accepted connection from %s\n", ip_str);
    
    // Handle communication with the client
    char buffer[1024];
    int bytes_read;

    while ((bytes_read = read(client_socket, buffer, sizeof(buffer))) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received string
        printf("Received from %s: %s\n", ip_str, buffer);
        write(client_socket, buffer, bytes_read); // Echo back the received data
    }

    printf("Connection from %s closed.\n", ip_str);
    close(client_socket);
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Prepare server address structure
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Firewall server is listening on port %d\n", PORT);

    while (1) {
        // Accept incoming connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Accept might fail but we keep listening
        }

        // Check if the incoming IP is allowed
        char ip_str[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(client_addr.sin_addr), ip_str, INET_ADDRSTRLEN);
        
        if (is_ip_allowed(ip_str)) {
            handle_client(client_socket, &client_addr);
        } else {
            printf("Connection attempt from disallowed IP: %s\n", ip_str);
            close(client_socket); // Reject connection by closing the socket
        }
    }

    // Cleanup
    close(server_socket);
    return 0;
}