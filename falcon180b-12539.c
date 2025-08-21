//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 256

typedef struct {
    int size;
    char mask[MAX_SUBNET_SIZE];
    char network[MAX_SUBNET_SIZE];
    char broadcast[MAX_SUBNET_SIZE];
    char hosts[MAX_SUBNETS][MAX_SUBNET_SIZE];
    int num_hosts;
} Subnet;

void init_subnet(Subnet *s, int size) {
    s->size = size;
    strcpy(s->mask, "255.255.255.0");
    strcpy(s->network, "192.168.0.0");
    strcpy(s->broadcast, "192.168.0.255");
    s->num_hosts = 0;
}

void add_host(Subnet *s, char *host) {
    strcpy(s->hosts[s->num_hosts], host);
    s->num_hosts++;
}

int main() {
    Subnet s;
    init_subnet(&s, 24);
    add_host(&s, "192.168.0.1");
    add_host(&s, "192.168.0.2");
    add_host(&s, "192.168.0.3");
    add_host(&s, "192.168.0.4");
    add_host(&s, "192.168.0.5");
    add_host(&s, "192.168.0.6");
    add_host(&s, "192.168.0.7");
    add_host(&s, "192.168.0.8");
    add_host(&s, "192.168.0.9");
    add_host(&s, "192.168.0.10");
    printf("Network: %s\n", s.network);
    printf("Broadcast: %s\n", s.broadcast);
    printf("Hosts:\n");
    for (int i = 0; i < s.num_hosts; i++) {
        printf("%s\n", s.hosts[i]);
    }
    return 0;
}