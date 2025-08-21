//Code Llama-13B DATASET v1.0 Category: Intrusion detection system ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_RULES 100
#define MAX_PACKETS 10000

typedef struct {
    char src_ip[16];
    char dst_ip[16];
    int src_port;
    int dst_port;
    int protocol;
} Packet;

typedef struct {
    char rule_name[16];
    char src_ip[16];
    char dst_ip[16];
    int src_port;
    int dst_port;
    int protocol;
    int action;
} Rule;

int main() {
    // Initialize the rules
    Rule rules[MAX_RULES];
    for (int i = 0; i < MAX_RULES; i++) {
        rules[i].rule_name[0] = '\0';
        rules[i].src_ip[0] = '\0';
        rules[i].dst_ip[0] = '\0';
        rules[i].src_port = 0;
        rules[i].dst_port = 0;
        rules[i].protocol = 0;
        rules[i].action = 0;
    }

    // Initialize the packets
    Packet packets[MAX_PACKETS];
    for (int i = 0; i < MAX_PACKETS; i++) {
        packets[i].src_ip[0] = '\0';
        packets[i].dst_ip[0] = '\0';
        packets[i].src_port = 0;
        packets[i].dst_port = 0;
        packets[i].protocol = 0;
    }

    // Add rules
    for (int i = 0; i < MAX_RULES; i++) {
        printf("Enter rule name: ");
        scanf("%s", rules[i].rule_name);
        printf("Enter src IP: ");
        scanf("%s", rules[i].src_ip);
        printf("Enter dst IP: ");
        scanf("%s", rules[i].dst_ip);
        printf("Enter src port: ");
        scanf("%d", &rules[i].src_port);
        printf("Enter dst port: ");
        scanf("%d", &rules[i].dst_port);
        printf("Enter protocol: ");
        scanf("%d", &rules[i].protocol);
        printf("Enter action: ");
        scanf("%d", &rules[i].action);
    }

    // Add packets
    for (int i = 0; i < MAX_PACKETS; i++) {
        printf("Enter src IP: ");
        scanf("%s", packets[i].src_ip);
        printf("Enter dst IP: ");
        scanf("%s", packets[i].dst_ip);
        printf("Enter src port: ");
        scanf("%d", &packets[i].src_port);
        printf("Enter dst port: ");
        scanf("%d", &packets[i].dst_port);
        printf("Enter protocol: ");
        scanf("%d", &packets[i].protocol);
    }

    // Check for intrusion
    for (int i = 0; i < MAX_PACKETS; i++) {
        for (int j = 0; j < MAX_RULES; j++) {
            if (strcmp(rules[j].src_ip, packets[i].src_ip) == 0 &&
                strcmp(rules[j].dst_ip, packets[i].dst_ip) == 0 &&
                rules[j].src_port == packets[i].src_port &&
                rules[j].dst_port == packets[i].dst_port &&
                rules[j].protocol == packets[i].protocol) {
                if (rules[j].action == 1) {
                    printf("Intrusion detected: %s\n", packets[i].src_ip);
                }
            }
        }
    }

    return 0;
}