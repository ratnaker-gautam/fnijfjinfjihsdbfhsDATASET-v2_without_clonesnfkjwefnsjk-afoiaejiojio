//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define ALLOW_LIST_SIZE 10

// Function prototypes
void handle_client(int client_socket);
void setup_firewall_rules();
int is_ip_allowed(const char *ip_address);
void log_denied_access(const char *ip_address);
void cleanup(int sig);

char allowed_ips[ALLOW_LIST_SIZE][INET_ADDRSTRLEN] = {
    "192.168.1.10",
    "192.168.1.20",
    "192.168.1.30",
    "10.0.0.15",
    "172.16.0.45",
    "192.0.2.1",
    "203.0.113.7",
    "198.51.100.5",
    "10.1.1.1",
    "192.168.1.100"
};

int main() {
    int socket_fd, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    // Cleanup signal handling
    signal(SIGINT, cleanup);

    // Create socket
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Socket bind failed");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(socket_fd, 3) < 0) {
        perror("Listen failed");
        close(socket_fd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall is running on port %d...\n", PORT);

    // Main loop for accepting connections
    while (1) {
        // Accept a client connection
        if ((client_socket = accept(socket_fd, (struct sockaddr *)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue;
        }

        // Handle the connected client
        handle_client(client_socket);
    }

    return 0;
}

// Function to handle incoming client connections
void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    char client_ip[INET_ADDRSTRLEN];
    int bytes_received;

    // Get client IP address
    inet_ntop(AF_INET, &((struct sockaddr_in *)&client_socket)->sin_addr, client_ip, sizeof(client_ip));
    
    printf("Connection from %s\n", client_ip);

    // Check if the client's IP is allowed
    if (!is_ip_allowed(client_ip)) {
        log_denied_access(client_ip);
        close(client_socket);
        return;
    }

    // Receive data from client
    bytes_received = recv(client_socket, buffer, sizeof(buffer), 0);
    if (bytes_received > 0) {
        // Echo the received data back
        send(client_socket, buffer, bytes_received, 0);
        printf("Echoed back to %s: %s\n", client_ip, buffer);
    }

    // Close the client socket
    close(client_socket);
    printf("Connection with %s closed.\n", client_ip);
}

// Function to check if the IP address is allowed
int is_ip_allowed(const char *ip_address) {
    for (int i = 0; i < ALLOW_LIST_SIZE; i++) {
        if (strcmp(ip_address, allowed_ips[i]) == 0) {
            return 1; // Allowed
        }
    }
    return 0; // Denied
}

// Function to log denied access attempts
void log_denied_access(const char *ip_address) {
    FILE *log_file = fopen("denied_access.log", "a");
    if (log_file) {
        fprintf(log_file, "Denied access attempt from IP: %s\n", ip_address);
        fclose(log_file);
    } else {
        perror("Failed to open log file");
    }
}

// Cleanup function for signal handling
void cleanup(int sig) {
    printf("\nShutting down firewall server...\n");
    exit(0);
}