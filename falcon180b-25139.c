//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of rules
#define MAX_RULES 100

// Define the structure of a rule
typedef struct {
    char source_ip[16];
    char dest_ip[16];
    char action;
} rule_t;

// Define the list of rules
rule_t rules[MAX_RULES];

// Define the number of rules
int num_rules = 0;

// Function to add a rule
void add_rule(char* source_ip, char* dest_ip, char action) {
    strcpy(rules[num_rules].source_ip, source_ip);
    strcpy(rules[num_rules].dest_ip, dest_ip);
    rules[num_rules].action = action;
    num_rules++;
}

// Function to check if a packet is allowed
char check_packet(char* source_ip, char* dest_ip) {
    for (int i = 0; i < num_rules; i++) {
        if (strcmp(rules[i].source_ip, source_ip) == 0 && strcmp(rules[i].dest_ip, dest_ip) == 0) {
            return rules[i].action;
        }
    }
    return 'D'; // Default action is deny
}

// Main function
int main() {
    // Add some rules
    add_rule("192.168.1.1", "192.168.1.2", 'A');
    add_rule("192.168.1.3", "192.168.1.4", 'D');

    // Check some packets
    char result = check_packet("192.168.1.1", "192.168.1.2");
    printf("%c\n", result); // A (allow)

    result = check_packet("192.168.1.3", "192.168.1.4");
    printf("%c\n", result); // D (deny)

    result = check_packet("192.168.1.5", "192.168.1.6");
    printf("%c\n", result); // D (deny, default action)

    return 0;
}