//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_RULES 100
#define LOG_FILE "firewall.log"

// Structure to define a firewall rule
typedef struct {
    char ip_address[INET_ADDRSTRLEN];
    int drop; // 1 to drop, 0 to allow
} firewall_rule_t;

// List of firewall rules
firewall_rule_t rules[MAX_RULES];
int rule_count = 0;

// Function to log entries
void log_entry(const char *message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file != NULL) {
        fprintf(log_file, "%s\n", message);
        fclose(log_file);
    } else {
        perror("Error opening log file");
    }
}

// Function to add a rule
void add_rule(const char *ip, int drop) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip_address, ip, INET_ADDRSTRLEN);
        rules[rule_count].drop = drop;
        rule_count++;
        char log_msg[100];
        snprintf(log_msg, sizeof(log_msg), "Rule added: %s - %s", ip, drop ? "DROP" : "ALLOW");
        log_entry(log_msg);
    } else {
        log_entry("Maximum rule limit reached!");
    }
}

// Function to check if an IP is blocked
int is_blocked(const char *ip) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip_address, ip) == 0) {
            return rules[i].drop;
        }
    }
    return 0; // Default to allow
}

// Function to simulate receiving a packet
void receive_packet(const char *source_ip) {
    char log_msg[100];
    
    if (is_blocked(source_ip)) {
        snprintf(log_msg, sizeof(log_msg), "Blocked packet from IP: %s", source_ip);
        log_entry(log_msg);
        printf("%s\n", log_msg);
    } else {
        snprintf(log_msg, sizeof(log_msg), "Allowed packet from IP: %s", source_ip);
        log_entry(log_msg);
        printf("%s\n", log_msg);
    }
}

// Main function
int main() {
    char command[50];
    
    // Adding initial rules
    add_rule("192.168.1.10", 1); // Block this IP
    add_rule("10.0.0.5", 0); // Allow this IP

    // User commands to manage Firewall
    printf("Simple Firewall Command Line Interface\n");
    printf("Enter 'add <ip> <drop>' to add a rule, 'check <ip>' to check a packet, or 'exit' to quit.\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strcmp(command, "exit") == 0) {
            break;
        }

        char action[10];
        char ip[INET_ADDRSTRLEN];
        int drop = -1;

        if (sscanf(command, "add %s %d", ip, &drop) == 2) {
            add_rule(ip, drop);
        } else if (sscanf(command, "check %s", ip) == 1) {
            receive_packet(ip);
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}