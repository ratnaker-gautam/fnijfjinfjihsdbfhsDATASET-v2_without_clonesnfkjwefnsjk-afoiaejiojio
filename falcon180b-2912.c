//Falcon-180B DATASET v1.0 Category: Firewall ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80
#define MAX_IP_LENGTH 16
#define MAX_PORT_LENGTH 6
#define IP_PORT_SEPARATOR ":"

typedef struct {
    char ip[MAX_IP_LENGTH];
    char port[MAX_PORT_LENGTH];
    int action;
} rule_t;

typedef struct {
    int num_rules;
    rule_t rules[MAX_RULES];
} firewall_t;

void add_rule(firewall_t* fw, char* ip_port, int action) {
    if (fw->num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules exceeded.\n");
        return;
    }

    char* colon = strchr(ip_port, IP_PORT_SEPARATOR);
    if (colon == NULL) {
        printf("Error: Invalid IP:PORT format.\n");
        return;
    }

    // Copy IP and PORT to rule struct
    strncpy(fw->rules[fw->num_rules].ip, ip_port, colon - ip_port);
    strncpy(fw->rules[fw->num_rules].port, colon + 1, MAX_PORT_LENGTH - 1);
    fw->rules[fw->num_rules].action = action;

    fw->num_rules++;
}

int match_rule(firewall_t* fw, char* ip, char* port) {
    for (int i = 0; i < fw->num_rules; i++) {
        if (strcmp(fw->rules[i].ip, ip) == 0 && strcmp(fw->rules[i].port, port) == 0) {
            return fw->rules[i].action;
        }
    }

    return -1;
}

int main() {
    firewall_t fw;
    fw.num_rules = 0;

    add_rule(&fw, "192.168.1.2:80", 1);
    add_rule(&fw, "192.168.1.3:443", 0);

    char* ip = "192.168.1.2";
    char* port = "80";
    int action = match_rule(&fw, ip, port);

    if (action == 1) {
        printf("Access allowed.\n");
    } else {
        printf("Access denied.\n");
    }

    return 0;
}