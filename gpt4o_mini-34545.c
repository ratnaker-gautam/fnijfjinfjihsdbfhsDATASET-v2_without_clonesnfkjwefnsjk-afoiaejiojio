//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_RULES 10

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int allow; // 1 for allow, 0 for deny
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *ip, int allow) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip, ip, INET_ADDRSTRLEN);
        rules[rule_count].allow = allow;
        rule_count++;
    } else {
        printf("Max rules reached.\n");
    }
}

int should_allow(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0) {
            return rules[i].allow;
        }
    }
    // By default deny if no rule matches
    return 0;
}

void print_rules() {
    printf("Current firewall rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("IP: %s, Action: %s\n", rules[i].ip, rules[i].allow ? "ALLOW" : "DENY");
    }
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};
    char client_ip[INET_ADDRSTRLEN];

    // Set up the firewall rules
    add_rule("192.168.1.100", 1); // Allow
    add_rule("192.168.1.200", 0); // Deny
    add_rule("10.0.0.1", 1);      // Allow

    // Print current rules
    print_rules();

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setsockopt failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_fd, (struct sockaddr *) &address, sizeof(address)) < 0) {
        perror("Bind failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    printf("Firewall is running and listening on port %d\n", PORT);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *) &address, (socklen_t *) &addrlen);
        if (new_socket < 0) {
            perror("Accept failed");
            break;
        }

        inet_ntop(AF_INET, &address.sin_addr, client_ip, sizeof(client_ip));
        printf("Connection attempt from %s\n", client_ip);

        if (should_allow(client_ip)) {
            printf("Connection from %s is allowed.\n", client_ip);
            send(new_socket, "Connection accepted\n", 20, 0);
        } else {
            printf("Connection from %s is denied.\n", client_ip);
            send(new_socket, "Connection denied\n", 18, 0);
        }

        close(new_socket);
    }

    close(server_fd);
    return 0;
}