//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 8080
#define BUFFER_SIZE 4096
#define MAX_CONNECTIONS 5

// Firewall rule structure
typedef struct {
    char ip[INET_ADDRSTRLEN];
    int allowed; // 1 for allowed, 0 for blocked
} FirewallRule;

// Function prototypes
void add_rule(FirewallRule *rules, int *rule_count, const char *ip, int allowed);
int check_ip(FirewallRule *rules, int rule_count, const char *ip);
void handle_client(int client_socket, FirewallRule *rules, int rule_count);

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char client_ip[INET_ADDRSTRLEN];
    FirewallRule rules[10];
    int rule_count = 0;

    // Define some initial firewall rules
    add_rule(rules, &rule_count, "192.168.1.10", 1); // Allow
    add_rule(rules, &rule_count, "192.168.1.20", 0); // Block
    add_rule(rules, &rule_count, "192.168.1.30", 1); // Allow

    // Create a socket
    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    int opt = 1;
    if (setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Setsockopt failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Initialize server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY; // Listen on all interfaces
    server_addr.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_socket, MAX_CONNECTIONS) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    printf("Firewall Listening on port %d...\n", PORT);

    // Main loop to accept clients
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Skip to next iteration
        }

        // Get client IP address
        inet_ntop(AF_INET, &(client_addr.sin_addr), client_ip, INET_ADDRSTRLEN);
        printf("Connection from %s\n", client_ip);

        // Check if client IP is allowed
        if (check_ip(rules, rule_count, client_ip)) {
            handle_client(client_socket, rules, rule_count);
        } else {
            printf("Connection from %s is blocked by firewall\n", client_ip);
            close(client_socket);
        }
    }

    // Cleanup
    close(server_socket);
    return 0;
}

// Function to add a rule to the firewall
void add_rule(FirewallRule *rules, int *rule_count, const char *ip, int allowed) {
    if (*rule_count < 10) {
        strncpy(rules[*rule_count].ip, ip, INET_ADDRSTRLEN);
        rules[*rule_count].allowed = allowed;
        (*rule_count)++;
    } else {
        fprintf(stderr, "Rule limit reached. Cannot add more rules.\n");
    }
}

// Function to check if the IP is allowed
int check_ip(FirewallRule *rules, int rule_count, const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return rules[i].allowed;
        }
    }
    return 1; // Allow access if no matching rule is found
}

// Function to handle the client connection
void handle_client(int client_socket, FirewallRule *rules, int rule_count) {
    char buffer[BUFFER_SIZE];
    int bytes_read;

    // Send welcome message
    const char *welcome_msg = "Welcome to the firewall service!\n";
    send(client_socket, welcome_msg, strlen(welcome_msg), 0);

    // Communication loop
    while ((bytes_read = recv(client_socket, buffer, BUFFER_SIZE - 1, 0)) > 0) {
        buffer[bytes_read] = '\0'; // Null-terminate the received message
        printf("Received: %s\n", buffer);
        send(client_socket, buffer, bytes_read, 0); // Echo back
    }

    if (bytes_read < 0) {
        perror("Recv failed");
    }

    // Close the connection
    close(client_socket);
    printf("Client disconnected.\n");
}