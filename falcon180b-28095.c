//Falcon-180B DATASET v1.0 Category: Firewall ; Style: active
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_RULES 100
#define MAX_RULE_LENGTH 100
#define MAX_IP_LENGTH 16
#define MAX_PORT_LENGTH 6

struct rule {
    char ip[MAX_IP_LENGTH];
    char port[MAX_PORT_LENGTH];
    int action;
};

struct rule rules[MAX_RULES];
int num_rules = 0;

void add_rule(char* ip, char* port, int action) {
    strcpy(rules[num_rules].ip, ip);
    strcpy(rules[num_rules].port, port);
    rules[num_rules].action = action;
    num_rules++;
}

int match_rule(char* ip, int port) {
    for(int i=0; i<num_rules; i++) {
        if(strcmp(rules[i].ip, ip) == 0 && rules[i].port[0] == '*' || strcmp(rules[i].port, port) == 0) {
            return rules[i].action;
        }
    }
    return 0;
}

int main() {
    add_rule("192.168.1.100", "80", 1);
    add_rule("192.168.1.101", "443", 1);
    add_rule("192.168.1.102", "22", 1);
    add_rule("192.168.1.103", "3389", 1);
    add_rule("192.168.1.104", "0", 0);

    while(1) {
        char ip[MAX_IP_LENGTH];
        char port[MAX_PORT_LENGTH];
        printf("Enter IP address: ");
        scanf("%s", ip);
        printf("Enter port number: ");
        scanf("%s", port);

        int action = match_rule(ip, atoi(port));

        if(action == 0) {
            printf("Blocked\n");
        } else {
            printf("Allowed\n");
        }
    }

    return 0;
}