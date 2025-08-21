//GEMINI-pro DATASET v1.0 Category: Firewall ; Style: portable
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <fcntl.h>
#include <sys/ioctl.h>

#define MAX_RULES 100
#define MAX_INTERFACES 100

struct rule {
    char interface[IFNAMSIZ];
    char protocol[10];
    char source_ip[INET_ADDRSTRLEN];
    unsigned short source_port;
    char destination_ip[INET_ADDRSTRLEN];
    unsigned short destination_port;
    int action;
};

struct firewall {
    struct rule rules[MAX_RULES];
    int num_rules;
    char interfaces[MAX_INTERFACES][IFNAMSIZ];
    int num_interfaces;
};

void add_rule(struct firewall *firewall, char *interface, char *protocol, char *source_ip, unsigned short source_port, char *destination_ip, unsigned short destination_port, int action) {
    strcpy(firewall->rules[firewall->num_rules].interface, interface);
    strcpy(firewall->rules[firewall->num_rules].protocol, protocol);
    strcpy(firewall->rules[firewall->num_rules].source_ip, source_ip);
    firewall->rules[firewall->num_rules].source_port = source_port;
    strcpy(firewall->rules[firewall->num_rules].destination_ip, destination_ip);
    firewall->rules[firewall->num_rules].destination_port = destination_port;
    firewall->rules[firewall->num_rules].action = action;
    firewall->num_rules++;
}

void list_rules(struct firewall *firewall) {
    for (int i = 0; i < firewall->num_rules; i++) {
        printf("%s %s %s %d %s %d %d\n", firewall->rules[i].interface, firewall->rules[i].protocol, firewall->rules[i].source_ip, firewall->rules[i].source_port, firewall->rules[i].destination_ip, firewall->rules[i].destination_port, firewall->rules[i].action);
    }
}

void add_interface(struct firewall *firewall, char *interface) {
    strcpy(firewall->interfaces[firewall->num_interfaces], interface);
    firewall->num_interfaces++;
}

void list_interfaces(struct firewall *firewall) {
    for (int i = 0; i < firewall->num_interfaces; i++) {
        printf("%s\n", firewall->interfaces[i]);
    }
}

int main() {
    struct firewall firewall;
    firewall.num_rules = 0;
    firewall.num_interfaces = 0;

    // Add some default rules
    add_rule(&firewall, "eth0", "tcp", "192.168.1.1", 80, "0.0.0.0", 0, 1);
    add_rule(&firewall, "eth0", "tcp", "192.168.1.2", 22, "0.0.0.0", 0, 1);
    add_rule(&firewall, "eth0", "udp", "192.168.1.3", 53, "0.0.0.0", 0, 1);

    // Add some default interfaces
    add_interface(&firewall, "eth0");
    add_interface(&firewall, "eth1");

    // List the rules
    list_rules(&firewall);

    // List the interfaces
    list_interfaces(&firewall);

    return 0;
}