//GPT-4o-mini DATASET v1.0 Category: Firewall ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

#define MAX_RULES 100
#define BUFFER_SIZE 2048

struct rule {
    char source_ip[16];
    char destination_ip[16];
    int allowed; // 1 for allow, 0 for deny
};

struct firewall {
    struct rule rules[MAX_RULES];
    int rule_count;
};

void display_rules(struct firewall *fw) {
    printf("Current firewall rules:\n");
    for (int i = 0; i < fw->rule_count; i++) {
        printf("Rule %d: Src:%s Dst:%s %s\n", 
               i + 1, 
               fw->rules[i].source_ip, 
               fw->rules[i].destination_ip, 
               fw->rules[i].allowed ? "ALLOW" : "DENY");
    }
}

int match_rule(struct firewall *fw, const char *src_ip, const char *dst_ip) {
    for (int i = 0; i < fw->rule_count; i++) {
        if (strcmp(fw->rules[i].source_ip, src_ip) == 0 && 
            strcmp(fw->rules[i].destination_ip, dst_ip) == 0) {
            return fw->rules[i].allowed;
        }
    }
    return 1; // Default to allow if no rule matches
}

void add_rule(struct firewall *fw, const char *src_ip, const char *dst_ip, int allowed) {
    if (fw->rule_count >= MAX_RULES) {
        printf("Maximum rule limit reached.\n");
        return;
    }
    strncpy(fw->rules[fw->rule_count].source_ip, src_ip, 15);
    fw->rules[fw->rule_count].source_ip[15] = '\0';
    strncpy(fw->rules[fw->rule_count].destination_ip, dst_ip, 15);
    fw->rules[fw->rule_count].destination_ip[15] = '\0';
    fw->rules[fw->rule_count].allowed = allowed;
    fw->rule_count++;
    printf("Added rule: %s to %s %s\n", src_ip, dst_ip, allowed ? "ALLOW" : "DENY");
}

void process_packet(struct firewall *fw, const char *src_ip, const char *dst_ip) {
    if (match_rule(fw, src_ip, dst_ip)) {
        printf("Packet from %s to %s: ALLOWED\n", src_ip, dst_ip);
    } else {
        printf("Packet from %s to %s: DENIED\n", src_ip, dst_ip);
    }
}

void firewall_main(struct firewall *fw) {
    add_rule(fw, "192.168.1.1", "192.168.1.2", 1);
    add_rule(fw, "192.168.1.3", "192.168.1.4", 0);
    add_rule(fw, "10.0.0.5", "10.0.0.6", 1);
    
    display_rules(fw);

    // Simulating packet processing
    process_packet(fw, "192.168.1.1", "192.168.1.2"); // Should be allowed
    process_packet(fw, "192.168.1.3", "192.168.1.4"); // Should be denied
    process_packet(fw, "10.0.0.5", "10.0.0.6");       // Should be allowed
    process_packet(fw, "10.0.0.7", "10.0.0.8");       // Should not match any rule (allowed by default)
}

int main() {
    struct firewall fw = {0}; // Initialize firewall structure
    firewall_main(&fw);
    return 0;
}