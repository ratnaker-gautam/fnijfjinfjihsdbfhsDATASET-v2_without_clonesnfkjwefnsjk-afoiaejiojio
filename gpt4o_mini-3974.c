//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_RULES 100
#define BUFFER_SIZE 1024

typedef struct {
    char ip[INET_ADDRSTRLEN]; // IP address
    int allow; // 1 if allowed, 0 if blocked
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *ip, int allow) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip, ip, INET_ADDRSTRLEN);
        rules[rule_count].allow = allow;
        rule_count++;
    } else {
        printf("Max rule limit reached.\n");
    }
}

int check_ip(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return rules[i].allow;
        }
    }
    return 1; // Default allow if not found
}

void handle_connection(int new_socket) {
    char buffer[BUFFER_SIZE];
    char client_ip[INET_ADDRSTRLEN];
    socklen_t addr_len;
    struct sockaddr_in client_addr;

    addr_len = sizeof(client_addr);
    if (getpeername(new_socket, (struct sockaddr*)&client_addr, &addr_len) != -1) {
        inet_ntop(AF_INET, &client_addr.sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Connection attempt from %s\n", client_ip);
    }

    if (check_ip(client_ip)) {
        // Allow the connection, send a simple response
        const char *response = "Connection allowed.\n";
        send(new_socket, response, strlen(response), 0);
    } else {
        // Block the connection
        const char *response = "Connection blocked.\n";
        send(new_socket, response, strlen(response), 0);
    }
    close(new_socket);
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    int port = 8080; // Specify port to listen on

    // Adding some default firewall rules
    add_rule("123.45.67.89", 0); // Block this IP
    add_rule("98.76.54.32", 1);  // Allow this IP

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }
    
    // Configure the server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);

    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Firewall running on port %d\n", port);

    // Accepting and handling connections
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }
        handle_connection(new_socket);
    }

    // Close the server socket (unreachable code in this setup)
    close(server_fd);
    return 0;
}