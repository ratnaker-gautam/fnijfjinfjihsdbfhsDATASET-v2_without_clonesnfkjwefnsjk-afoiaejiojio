//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUF_SIZE 1024
#define MAX_RULES 100

typedef struct {
    char ip[INET_ADDRSTRLEN];
    char action[10]; // "ALLOW" or "DENY"
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *ip, const char *action) {
    if (rule_count >= MAX_RULES) {
        fprintf(stderr, "Failed to add rule: Maximum number of rules reached.\n");
        return;
    }
    
    strncpy(rules[rule_count].ip, ip, INET_ADDRSTRLEN);
    strncpy(rules[rule_count].action, action, sizeof(rules[rule_count].action));
    rule_count++;
}

void display_rules() {
    printf("Current Firewall Rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("%d: %s - %s\n", i + 1, rules[i].ip, rules[i].action);
    }
}

int check_rule(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            if (strcmp(rules[i].action, "DENY") == 0) {
                return 0; // Connection denied
            }
            return 1; // Connection allowed
        }
    }
    return 1; // Default action: allowed if no rule matches
}

void handle_client(int client_socket, struct sockaddr_in client_addr) {
    char buffer[BUF_SIZE];
    char ip_str[INET_ADDRSTRLEN];
    inet_ntop(AF_INET, &client_addr.sin_addr, ip_str, sizeof(ip_str));

    // Check if the connection should be allowed
    if (check_rule(ip_str) == 0) {
        printf("Connection from %s denied.\n", ip_str);
        close(client_socket);
        return;
    }

    printf("Connection from %s allowed.\n", ip_str);
    int read_size = recv(client_socket, buffer, BUF_SIZE, 0);
    if (read_size > 0) {
        buffer[read_size] = '\0';
        printf("Received: %s\n", buffer);
        send(client_socket, "Message received", 16, 0);
    }

    close(client_socket);
}

void start_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Firewall server started on port %d\n", PORT);
    while (1) {
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue; // Continue to accept next connections
        }
        handle_client(client_socket, client_addr);
    }

    close(server_socket);
}

int main() {
    add_rule("192.168.1.100", "DENY");
    add_rule("192.168.1.101", "ALLOW");
    add_rule("192.168.1.102", "ALLOW");
    
    display_rules();
    start_server();

    return 0;
}