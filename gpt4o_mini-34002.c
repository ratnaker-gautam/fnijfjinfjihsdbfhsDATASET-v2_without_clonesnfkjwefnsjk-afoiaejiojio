//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

// Struct to represent a Firewall rule
typedef struct {
    char ip[INET_ADDRSTRLEN];
    int action; // 1 for block, 0 for allow
} FirewallRule;

// A simple firewall with a fixed set of rules
FirewallRule firewall_rules[MAX_CONNECTIONS];
int rule_count = 0;

// Function to add a new rule to the firewall
void add_rule(const char *ip, int action) {
    if (rule_count < MAX_CONNECTIONS) {
        strncpy(firewall_rules[rule_count].ip, ip, INET_ADDRSTRLEN);
        firewall_rules[rule_count].action = action;
        rule_count++;
        printf("Rule added: %s -> %s\n", ip, (action == 1) ? "BLOCK" : "ALLOW");
    } else {
        printf("Error: Maximum number of rules reached.\n");
    }
}

// Function to check if an IP is blocked by the firewall
int is_blocked(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(firewall_rules[i].ip, ip) == 0) {
            return firewall_rules[i].action;
        }
    }
    return 0; // Default action is allow
}

// Main server function
void start_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Define the type of socket created
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the specified IP and port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, MAX_CONNECTIONS) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            continue; // Continue accepting next connections
        }

        // Get the IP address of the connected client
        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &address.sin_addr, client_ip, sizeof(client_ip));
        printf("Connection from %s\n", client_ip);

        // Check if the IP is blocked by the firewall
        if (is_blocked(client_ip) == 1) {
            printf("Blocked connection attempt from %s\n", client_ip);
            close(new_socket);
            continue; // Block this connection
        }

        // Read data from the socket
        int valread = read(new_socket, buffer, BUFFER_SIZE);
        buffer[valread] = '\0'; // Null-terminate the string
        printf("Received: %s\n", buffer);

        // Echo the data back to the client
        send(new_socket, buffer, strlen(buffer), 0);
        printf("Echoed back: %s\n", buffer);

        // Close the socket
        close(new_socket);
    }
}

// Main function
int main() {
    // Adding some example rules
    add_rule("192.168.1.5", 1); // Block IP 192.168.1.5
    add_rule("10.0.0.20", 0); // Allow IP 10.0.0.20
    
    // Start the server
    start_server();

    return 0;
}