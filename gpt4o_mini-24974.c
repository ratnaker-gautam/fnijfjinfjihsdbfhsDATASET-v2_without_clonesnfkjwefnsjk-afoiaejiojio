//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define MAX_RULES 10
#define BUFFER_SIZE 1024

typedef struct {
    char action[10]; // "ALLOW" or "BLOCK"
    char ip[INET_ADDRSTRLEN];
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *action, const char *ip) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].action, action, sizeof(rules[rule_count].action) - 1);
        strncpy(rules[rule_count].ip, ip, sizeof(rules[rule_count].ip) - 1);
        rule_count++;
    } else {
        printf("Max rules reached, can't add more.\n");
    }
}

int check_rule(const char *incoming_ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, incoming_ip) == 0) {
            return strcmp(rules[i].action, "ALLOW") == 0 ? 0 : 1; // 0 = ALLOW, 1 = BLOCK
        }
    }
    return 0; // Default is ALLOW if no rules match
}

void print_rules() {
    printf("Current Firewall Rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("%s: %s\n", rules[i].action, rules[i].ip);
    }
}

int main() {
    // Initialize the rules
    add_rule("BLOCK", "192.168.1.100");
    add_rule("ALLOW", "192.168.1.200");
    add_rule("BLOCK", "10.0.0.5");
    
    print_rules();

    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Attach socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Configure address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening
    if (listen(server_fd, 3) < 0) {
        perror("Listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        printf("Waiting for incoming connections...\n");
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept");
            exit(EXIT_FAILURE);
        }

        char *incoming_ip = inet_ntoa(address.sin_addr);
        printf("Connection from %s\n", incoming_ip);

        if (check_rule(incoming_ip) == 1) {
            printf("Connection from %s blocked by firewall.\n", incoming_ip);
            close(new_socket);
            continue;
        }

        printf("Connection from %s allowed.\n", incoming_ip);
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Received: %s\n", buffer);
        send(new_socket, "Message received\n", 17, 0);
        close(new_socket);
    }

    return 0;
}