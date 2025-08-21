//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: random
// Firewall v1.0

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char *source_ip;
    char *destination_ip;
    int source_port;
    int destination_port;
    char *protocol;
    char *action;
} FirewallRule;

FirewallRule rules[MAX_RULES];
int num_rules = 0;

void load_rules(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("fopen");
        exit(1);
    }

    char line[MAX_RULE_LENGTH];
    while (fgets(line, MAX_RULE_LENGTH, fp) != NULL) {
        if (line[0] == '#') {
            continue;
        }

        char *fields[6];
        int num_fields = 0;
        char *field = strtok(line, ",");
        while (field != NULL) {
            fields[num_fields++] = field;
            field = strtok(NULL, ",");
        }

        if (num_fields != 6) {
            fprintf(stderr, "Invalid rule: %s", line);
            continue;
        }

        FirewallRule rule;
        rule.source_ip = fields[0];
        rule.destination_ip = fields[1];
        rule.source_port = atoi(fields[2]);
        rule.destination_port = atoi(fields[3]);
        rule.protocol = fields[4];
        rule.action = fields[5];

        rules[num_rules++] = rule;
    }

    fclose(fp);
}

int match_rule(FirewallRule *rule, struct sockaddr_in *addr) {
    if (strcmp(rule->source_ip, "*") != 0 && strcmp(rule->source_ip, inet_ntoa(addr->sin_addr)) != 0) {
        return 0;
    }

    if (strcmp(rule->destination_ip, "*") != 0 && strcmp(rule->destination_ip, inet_ntoa(addr->sin_addr)) != 0) {
        return 0;
    }

    if (rule->source_port != 0 && rule->source_port != ntohs(addr->sin_port)) {
        return 0;
    }

    if (rule->destination_port != 0 && rule->destination_port != ntohs(addr->sin_port)) {
        return 0;
    }

    if (strcmp(rule->protocol, "*") != 0 && strcmp(rule->protocol, "tcp") != 0 && strcmp(rule->protocol, "udp") != 0) {
        return 0;
    }

    return 1;
}

void process_packet(struct sockaddr_in *addr, char *buffer, int len) {
    for (int i = 0; i < num_rules; i++) {
        FirewallRule *rule = &rules[i];

        if (match_rule(rule, addr)) {
            if (strcmp(rule->action, "allow") == 0) {
                // Allow the packet
                return;
            } else if (strcmp(rule->action, "deny") == 0) {
                // Deny the packet
                return;
            } else {
                // Drop the packet
                return;
            }
        }
    }

    // Default action: drop the packet
    return;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s <interface> <rules file>\n", argv[0]);
        exit(1);
    }

    char *interface = argv[1];
    char *rules_file = argv[2];

    load_rules(rules_file);

    int sockfd = socket(AF_INET, SOCK_RAW, IPPROTO_RAW);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(interface);

    int ret = bind(sockfd, (struct sockaddr *)&addr, sizeof(addr));
    if (ret < 0) {
        perror("bind");
        exit(1);
    }

    while (1) {
        char buffer[4096];
        int len = recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);
        if (len < 0) {
            perror("recvfrom");
            continue;
        }

        process_packet(&addr, buffer, len);
    }

    close(sockfd);

    return 0;
}