//Falcon-180B DATASET v1.0 Category: Firewall ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 80
#define MAX_IP_LENGTH 16

typedef struct {
    char action;
    char protocol;
    char source_ip[MAX_IP_LENGTH];
    char destination_ip[MAX_IP_LENGTH];
    char source_port[6];
    char destination_port[6];
} rule_t;

void add_rule(rule_t rules[], int num_rules, char* rule_str) {
    if (num_rules >= MAX_RULES) {
        printf("Error: Maximum number of rules exceeded.\n");
        return;
    }

    char action = rule_str[0];
    char protocol = rule_str[1];
    char* source_ip_start = &rule_str[2];
    char* destination_ip_start = &rule_str[strcspn(rule_str, " ") + 1];

    strncpy(rules[num_rules].source_ip, source_ip_start, MAX_IP_LENGTH);
    rules[num_rules].source_ip[MAX_IP_LENGTH - 1] = '\0';

    strncpy(rules[num_rules].destination_ip, destination_ip_start, MAX_IP_LENGTH);
    rules[num_rules].destination_ip[MAX_IP_LENGTH - 1] = '\0';

    char* source_port_start = &rule_str[strcspn(destination_ip_start, ":") + 1];
    char* destination_port_start = &rule_str[strcspn(source_port_start, " ") + 1];

    strncpy(rules[num_rules].source_port, source_port_start, 6);
    rules[num_rules].source_port[5] = '\0';

    strncpy(rules[num_rules].destination_port, destination_port_start, 6);
    rules[num_rules].destination_port[5] = '\0';

    rules[num_rules].action = action;
    rules[num_rules].protocol = protocol;

    num_rules++;
}

int main() {
    rule_t rules[MAX_RULES];
    int num_rules = 0;

    add_rule(rules, num_rules, "A S 192.168.1.1 192.168.1.2 80 80");
    add_rule(rules, num_rules, "A D 192.168.1.2 192.168.1.1 80 80");
    add_rule(rules, num_rules, "D S 192.168.1.2 192.168.1.1 80 80");
    add_rule(rules, num_rules, "D D 192.168.1.1 192.168.1.2 80 80");

    time_t now = time(NULL);
    struct tm* tm = localtime(&now);

    printf("Current date and time: %s", asctime(tm));

    return 0;
}