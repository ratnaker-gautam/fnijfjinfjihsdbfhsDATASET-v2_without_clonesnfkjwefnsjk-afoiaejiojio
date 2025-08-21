//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_RULES 100
#define BUFFER_SIZE 1024

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int port;
    char action[10]; // "ALLOW" or "DENY"
} Rule;

Rule firewall_rules[MAX_RULES];
int rule_count = 0;

void add_rule(char *ip, int port, char *action) {
    if (rule_count >= MAX_RULES) {
        printf("Cannot add more rules, limit reached.\n");
        return;
    }
    strncpy(firewall_rules[rule_count].ip, ip, INET_ADDRSTRLEN);
    firewall_rules[rule_count].port = port;
    strncpy(firewall_rules[rule_count].action, action, sizeof(firewall_rules[rule_count].action) - 1);
    rule_count++;
    printf("Rule added: %s:%d -> %s\n", ip, port, action);
}

void display_rules() {
    printf("Current firewall rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("Rule %d: %s:%d -> %s\n", i + 1, firewall_rules[i].ip, firewall_rules[i].port, firewall_rules[i].action);
    }
}

int match_rule(const char *ip, int port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(firewall_rules[i].ip, ip) == 0 && firewall_rules[i].port == port) {
            return (strcmp(firewall_rules[i].action, "ALLOW") == 0) ? 1 : -1;
        }
    }
    return 0; // No match found
}

void handle_packet(const char *source_ip, int source_port) {
    int rule_result = match_rule(source_ip, source_port);
    if (rule_result == 1) {
        printf("Packet from %s:%d ALLOWED\n", source_ip, source_port);
    } else if (rule_result == -1) {
        printf("Packet from %s:%d DENIED\n", source_ip, source_port);
    } else {
        printf("Packet from %s:%d NOT FOUND IN RULES, ALLOWING BY DEFAULT\n", source_ip, source_port);
    }
}

void init_firewall() {
    add_rule("192.168.1.1", 80, "ALLOW");
    add_rule("192.168.1.2", 22, "DENY");
    add_rule("192.168.1.3", 443, "ALLOW");
}

int main() {
    init_firewall();
    display_rules();
    
    char buffer[BUFFER_SIZE];
    char source_ip[INET_ADDRSTRLEN];
    int source_port;

    while (1) {
        printf("Enter packet source (IP:PORT) or 'exit' to quit: ");
        fgets(buffer, sizeof(buffer), stdin);

        if (strncmp(buffer, "exit", 4) == 0) {
            break;
        }

        // Parse user input in the form of ip:port
        char *token = strtok(buffer, ":");
        if (token != NULL) {
            strncpy(source_ip, token, INET_ADDRSTRLEN);
            token = strtok(NULL, ":");
            if (token != NULL) {
                source_port = atoi(token);
                handle_packet(source_ip, source_port);
            } else {
                printf("Invalid input format. Use IP:PORT.\n");
            }
        } else {
            printf("Invalid input format. Use IP:PORT.\n");
        }
    }
    
    return 0;
}