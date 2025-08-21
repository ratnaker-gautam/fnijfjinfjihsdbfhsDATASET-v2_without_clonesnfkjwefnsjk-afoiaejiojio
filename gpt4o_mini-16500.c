//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_RULES 10
#define BUFFER_SIZE 2048

typedef struct {
    char ip[INET_ADDRSTRLEN];
    int port;
    int allowed; // 1 for allow, 0 for deny
} FirewallRule;

FirewallRule rules[MAX_RULES];
int rule_count = 0;

void add_rule(const char* ip, int port, int allowed) {
    if (rule_count < MAX_RULES) {
        strncpy(rules[rule_count].ip, ip, INET_ADDRSTRLEN);
        rules[rule_count].port = port;
        rules[rule_count].allowed = allowed;
        rule_count++;
    } else {
        printf("Rule limit reached, cannot add more rules.\n");
    }
}

int check_rule(const char* ip, int port) {
    for (int i = 0; i < rule_count; i++) {
        if (strcmp(rules[i].ip, ip) == 0 && rules[i].port == port) {
            return rules[i].allowed;
        }
    }
    return 1; // Default allow if no matching rule found
}

void process_packet(const char* ip, int port) {
    printf("Processing packet from %s:%d...\n", ip, port);
    int allowed = check_rule(ip, port);
    if (allowed) {
        printf("Packet allowed: %s:%d\n", ip, port);
    } else {
        printf("Packet denied: %s:%d\n", ip, port);
    }
}

void setup_rules() {
    add_rule("192.168.1.100", 8080, 1); // allow
    add_rule("192.168.1.101", 8080, 0); // deny
    add_rule("10.0.0.5", 80, 1);        // allow
    add_rule("10.0.0.6", 80, 0);        // deny
}

int main() {
    char ip[INET_ADDRSTRLEN];
    int port;

    setup_rules();

    // Simulated incoming packets
    const char* test_ips[] = {
        "192.168.1.100",
        "192.168.1.101",
        "10.0.0.5",
        "10.0.0.6",
        "192.168.1.102" // default allow
    };

    const int test_ports[] = {8080, 8080, 80, 80, 8080};

    for (int i = 0; i < sizeof(test_ips) / sizeof(test_ips[0]); i++) {
        strncpy(ip, test_ips[i], INET_ADDRSTRLEN);
        port = test_ports[i];
        process_packet(ip, port);
    }

    return 0;
}