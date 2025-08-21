//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PACKETS 100

typedef struct {
    char* source_ip;
    char* destination_ip;
    char* source_port;
    char* destination_port;
    char* protocol;
    char* action;
    char* reason;
} Packet;

typedef struct {
    int count;
    Packet packets[MAX_PACKETS];
} Firewall;

void initialize_firewall(Firewall* firewall) {
    firewall->count = 0;
    memset(firewall->packets, 0, sizeof(firewall->packets));
}

void add_packet(Firewall* firewall, char* source_ip, char* destination_ip, char* source_port, char* destination_port, char* protocol, char* action, char* reason) {
    if (firewall->count < MAX_PACKETS) {
        firewall->packets[firewall->count].source_ip = strdup(source_ip);
        firewall->packets[firewall->count].destination_ip = strdup(destination_ip);
        firewall->packets[firewall->count].source_port = strdup(source_port);
        firewall->packets[firewall->count].destination_port = strdup(destination_port);
        firewall->packets[firewall->count].protocol = strdup(protocol);
        firewall->packets[firewall->count].action = strdup(action);
        firewall->packets[firewall->count].reason = strdup(reason);
        firewall->count++;
    } else {
        printf("Maximum packet limit reached. Cannot add more packets.\n");
    }
}

void print_firewall(Firewall* firewall) {
    int i;
    printf("Firewall:\n");
    for (i = 0; i < firewall->count; i++) {
        printf("Packet %d:\n", i + 1);
        printf("Source IP: %s\n", firewall->packets[i].source_ip);
        printf("Destination IP: %s\n", firewall->packets[i].destination_ip);
        printf("Source Port: %s\n", firewall->packets[i].source_port);
        printf("Destination Port: %s\n", firewall->packets[i].destination_port);
        printf("Protocol: %s\n", firewall->packets[i].protocol);
        printf("Action: %s\n", firewall->packets[i].action);
        printf("Reason: %s\n", firewall->packets[i].reason);
        printf("\n");
    }
}

int main() {
    Firewall firewall;
    initialize_firewall(&firewall);

    add_packet(&firewall, "192.168.1.1", "192.168.2.1", "80", "443", "TCP", "allow", "Allowed traffic");
    add_packet(&firewall, "192.168.2.1", "192.168.1.1", "443", "80", "TCP", "deny", "Blocked traffic");

    print_firewall(&firewall);

    return 0;
}