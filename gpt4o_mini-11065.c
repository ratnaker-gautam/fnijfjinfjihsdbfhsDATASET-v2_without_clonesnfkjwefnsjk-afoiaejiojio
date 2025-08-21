//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_RULES 100

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int block; // 1 for block, 0 for allow
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void load_rules() {
    // Example rules (you can modify this part to load from a file)
    strcpy(rules[0].ip, "192.168.1.100");
    rules[0].block = 1; // Block this IP
    strcpy(rules[1].ip, "192.168.1.101");
    rules[1].block = 0; // Allow this IP
    rule_count = 2;
}

int check_access(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return rules[i].block; // Return block status
        }
    }
    return 0; // Default to allowing access
}

void log_connection(const char *ip, int status) {
    FILE *log_file = fopen("firewall_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "IP: %s - %s\n", ip, status ? "BLOCKED" : "ALLOWED");
        fclose(log_file);
    }
}

void handle_connection(int client_socket) {
    char buffer[BUFFER_SIZE];
    struct sockaddr_in client_addr;
    socklen_t addr_len = sizeof(client_addr);
    
    // Get client details
    getpeername(client_socket, (struct sockaddr*)&client_addr, &addr_len);
    char client_ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, sizeof(client_ip));

    // Check if connection should be allowed or blocked
    int access_status = check_access(client_ip);
    log_connection(client_ip, access_status);

    if (access_status) { 
        // Block the connection
        close(client_socket);
        printf("Connection from %s rejected!\n", client_ip);
    } else {
        // Accept connection and send a response
        snprintf(buffer, sizeof(buffer), "Hello from the firewall!\n");
        send(client_socket, buffer, strlen(buffer), 0);
        printf("Connection from %s accepted.\n", client_ip);
        close(client_socket);
    }
}

int main() {
    load_rules();

    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;

    // Create socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Configure server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listen for connections
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Firewall is running on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        socklen_t addr_len = sizeof(client_addr);
        if ((client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len)) < 0) {
            perror("Accept failed");
            continue; // Keep accepting connections
        }

        // Handle the connection
        handle_connection(client_socket);
    }

    // Close server socket
    close(server_socket);
    return 0;
}