//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024
#define MAX_RULES 10

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int port;
} Rule;

Rule firewall_rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char* ip, int port) {
    if (rule_count < MAX_RULES) {
        strncpy(firewall_rules[rule_count].ip, ip, INET_ADDRSTRLEN);
        firewall_rules[rule_count].port = port;
        rule_count++;
        printf("Rule added: %s:%d\n", ip, port);
    } else {
        printf("Max rule limit reached! Cannot add more rules.\n");
    }
}

int match_rule(const char* ip, int port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(firewall_rules[i].ip, ip) == 0 && firewall_rules[i].port == port) {
            return 1; // Match found
        }
    }
    return 0; // No match found
}

void log_request(const char* ip, int port) {
    FILE *log_file = fopen("firewall_log.txt", "a");
    if (log_file) {
        fprintf(log_file, "Blocked: %s:%d\n", ip, port);
        fclose(log_file);
    } else {
        perror("Could not open log file");
    }
}

void start_firewall() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }
    
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Firewall running... Waiting for connections on port %d\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, 
                                 (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &address.sin_addr, client_ip, INET_ADDRSTRLEN);
        int client_port = ntohs(address.sin_port);
        
        printf("Connection from %s:%d\n", client_ip, client_port);
        
        if (match_rule(client_ip, client_port)) {
            printf("Connection allowed: %s:%d\n", client_ip, client_port);
        } else {
            printf("Connection blocked: %s:%d\n", client_ip, client_port);
            log_request(client_ip, client_port);
            close(new_socket);
            continue; // Skip further processing for blocked request
        }

        char buffer[BUF_SIZE] = {0};
        read(new_socket, buffer, BUF_SIZE);
        printf("Received data: %s\n", buffer);

        const char *response = "Message received!";
        send(new_socket, response, strlen(response), 0);
        close(new_socket);
    }
}

int main() {
    add_rule("192.168.0.10", PORT);
    add_rule("192.168.0.20", PORT);

    start_firewall();
    
    return 0;
}