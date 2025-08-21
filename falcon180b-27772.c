//Falcon-180B DATASET v1.0 Category: Firewall ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100

typedef struct {
    char source_ip[16];
    char dest_ip[16];
    char protocol[10];
    int source_port;
    int dest_port;
    int action;
} rule_t;

int main() {
    int num_rules = 0;
    rule_t rules[MAX_RULES];

    memset(rules, 0, sizeof(rules));

    printf("Enter firewall rules in the format:\n");
    printf("source_ip dest_ip protocol source_port dest_port action\n");
    printf("For example:\n");
    printf("192.168.0.1 10.0.0.1 tcp 80 80 allow\n");
    printf("192.168.0.1 10.0.0.1 tcp 22 22 deny\n");

    while (fgets(rules[num_rules].source_ip, sizeof(rules[num_rules].source_ip), stdin)!= NULL) {
        sscanf(rules[num_rules].source_ip, "%[^ ] %[^ ] %[^ ] %d %d %d",
               rules[num_rules].dest_ip,
               rules[num_rules].protocol,
               &rules[num_rules].source_port,
               &rules[num_rules].dest_port,
               &rules[num_rules].action);
        num_rules++;
    }

    printf("Firewall rules:\n");
    for (int i = 0; i < num_rules; i++) {
        printf("%s -> %s %s %d -> %d %s\n",
               rules[i].source_ip,
               rules[i].dest_ip,
               rules[i].protocol,
               rules[i].source_port,
               rules[i].dest_port,
               (rules[i].action == 1? "allow" : "deny"));
    }

    return 0;
}