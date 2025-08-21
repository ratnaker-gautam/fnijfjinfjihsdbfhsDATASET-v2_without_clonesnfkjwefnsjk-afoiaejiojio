//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_RULES 100
#define IP_LENGTH 16

typedef struct {
    char ip[IP_LENGTH];
    int allow; // 1 for allow, 0 for deny
} Rule;

Rule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char* ip, int allow) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip, ip, IP_LENGTH);
        rules[rule_count].allow = allow;
        rule_count++;
    } else {
        printf("Max rules reached. Cannot add more.\n");
    }
}

int check_packet(const char* packet_ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, packet_ip) == 0) {
            return rules[i].allow;
        }
    }
    return 0; // Default action is deny
}

void display_rules() {
    printf("\nCurrent rules:\n");
    for (int i = 0; i < rule_count; i++) {
        printf("IP: %s, Action: %s\n", rules[i].ip, rules[i].allow ? "ALLOW" : "DENY");
    }
}

void simulate_packet(const char* packet_ip) {
    printf("\nSimulating packet from IP: %s\n", packet_ip);
    int action = check_packet(packet_ip);
    if (action) {
        printf("Packet from %s ALLOWED\n", packet_ip);
    } else {
        printf("Packet from %s DENIED\n", packet_ip);
    }
}

int main() {
    char command[256];
    char ip[IP_LENGTH];
    int allow;

    // Sample rules
    add_rule("192.168.1.1", 1);
    add_rule("192.168.1.2", 0);
    
    // Display initial rules
    display_rules();

    while (1) {
        printf("\nEnter command (add/check/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "add") == 0) {
            printf("Enter IP address: ");
            fgets(ip, sizeof(ip), stdin);
            ip[strcspn(ip, "\n")] = 0; // Remove newline character
            
            printf("Allow (1) or Deny (0): ");
            scanf("%d", &allow);
            getchar(); // Consume leftover newline character
            
            add_rule(ip, allow);
            display_rules();
        } else if (strcmp(command, "check") == 0) {
            printf("Enter IP to check: ");
            fgets(ip, sizeof(ip), stdin);
            ip[strcspn(ip, "\n")] = 0; // Remove newline character

            simulate_packet(ip);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        } else {
            printf("Unknown command. Use 'add', 'check', or 'exit'.\n");
        }
    }

    return 0;
}