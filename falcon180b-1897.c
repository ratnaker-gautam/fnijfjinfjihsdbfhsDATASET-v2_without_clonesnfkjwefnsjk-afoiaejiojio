//Falcon-180B DATASET v1.0 Category: Firewall ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdbool.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char source_ip[16];
    char dest_ip[16];
    char protocol[16];
    char source_port[16];
    char dest_port[16];
    char action;
} rule_t;

rule_t rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *rule_str) {
    char *token;
    int i = 0;
    rule_t rule;

    token = strtok(rule_str, " ");
    strcpy(rule.action, token);

    while ((token = strtok(NULL, " "))!= NULL) {
        switch (i) {
            case 0:
                strcpy(rule.source_ip, token);
                break;
            case 1:
                strcpy(rule.dest_ip, token);
                break;
            case 2:
                strcpy(rule.protocol, token);
                break;
            case 3:
                strcpy(rule.source_port, token);
                break;
            case 4:
                strcpy(rule.dest_port, token);
                break;
            default:
                break;
        }
        i++;
    }

    rules[num_rules++] = rule;
}

int match_rule(char *packet) {
    int i = 0;
    rule_t rule;

    while (i < num_rules) {
        if (strstr(packet, rules[i].source_ip) &&
            strstr(packet, rules[i].dest_ip) &&
            strstr(packet, rules[i].protocol) &&
            strstr(packet, rules[i].source_port) &&
            strstr(packet, rules[i].dest_port)) {
            return rules[i].action == 'A'? 1 : 0;
        }
        i++;
    }

    return 0;
}

void process_packet(char *packet) {
    int match = match_rule(packet);

    if (match) {
        printf("Packet allowed.\n");
    } else {
        printf("Packet denied.\n");
    }
}

int main() {
    char packet[1024];

    while (1) {
        memset(packet, 0, sizeof(packet));
        fgets(packet, sizeof(packet), stdin);

        process_packet(packet);
    }

    return 0;
}