//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <unistd.h>
#include <arpa/inet.h>

#define MAX_RULES 100
#define BUFFER_SIZE 1024

typedef struct {
    char action[10]; // Allow or Deny
    char protocol[10]; // TCP or UDP
    char source_ip[16]; // Source IP
    char dest_ip[16]; // Destination IP
    int source_port; // Source Port
    int dest_port; // Destination Port
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char *action, const char *protocol, 
              const char *src_ip, const char *dst_ip, 
              int src_port, int dst_port) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].action, action, 10);
        strncpy(rules[rule_count].protocol, protocol, 10);
        strncpy(rules[rule_count].source_ip, src_ip, 16);
        strncpy(rules[rule_count].dest_ip, dst_ip, 16);
        rules[rule_count].source_port = src_port;
        rules[rule_count].dest_port = dst_port;
        rule_count++;
    } else {
        printf("Maximum rules reached!\n");
    }
}

int check_rule(const char *protocol, const char *src_ip, const char *dst_ip, 
               int src_port, int dest_port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].protocol, protocol) == 0 &&
            strcmp(rules[i].source_ip, src_ip) == 0 &&
            strcmp(rules[i].dest_ip, dst_ip) == 0 &&
            rules[i].source_port == src_port &&
            rules[i].dest_port == dest_port) {
            return strcmp(rules[i].action, "allow") == 0 ? 1 : -1;
        }
    }
    return 0; // No matching rule, allow by default
}

void display_rules() {
    printf("Current Firewall Rules:\n");
    printf("-------------------------------------------------------\n");
    printf("| Action | Protocol | Source IP | Dest IP | S Port | D Port |\n");
    printf("-------------------------------------------------------\n");
    for (int i = 0; i < rule_count; i++) {
        printf("| %s  | %s   | %s  | %s  | %d     | %d    |\n",
               rules[i].action, rules[i].protocol, 
               rules[i].source_ip, rules[i].dest_ip, 
               rules[i].source_port, rules[i].dest_port);
    }
    printf("-------------------------------------------------------\n");
}

int main() {
    // Adding some default rules for our firewall
    add_rule("allow", "TCP", "192.168.1.100", "192.168.1.200", 1000, 2000);
    add_rule("deny", "UDP", "192.168.1.100", "192.168.1.200", 1000, 2000);
    
    // Display current rules
    display_rules();
    
    // Simulate packets to process
    char protocol[10];
    char src_ip[16];
    char dst_ip[16];
    int src_port, dest_port;

    // Simulate packet inspection
    while (1) {
        printf("\nEnter protocol (TCP/UDP), source IP, destination IP, source port, destination port:\n");
        int ret = scanf("%s %s %s %d %d", protocol, src_ip, dst_ip, &src_port, &dest_port);
        
        if (ret < 5) {
            printf("Exiting... Insufficient input.\n");
            break;
        }

        int result = check_rule(protocol, src_ip, dst_ip, src_port, dest_port);
        
        if (result == 1) {
            printf("Packet Allowed.\n");
        } else if (result == -1) {
            printf("Packet Denied.\n");
        } else {
            printf("No matching rule found, allowing the packet by default.\n");
        }
    }
    
    return 0;
}