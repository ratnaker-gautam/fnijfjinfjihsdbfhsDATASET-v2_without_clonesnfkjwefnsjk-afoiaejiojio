//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

typedef struct {
    char name[32];
    char ip[16];
    char mask[16];
    char gateway[16];
    char dns[64];
} subnet_t;

subnet_t subnets[MAX_SUBNETS];

int num_subnets = 0;

void add_subnet(char* name, char* ip, char* mask, char* gateway, char* dns) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[num_subnets].name, name, 32);
    strncpy(subnets[num_subnets].ip, ip, 16);
    strncpy(subnets[num_subnets].mask, mask, 16);
    strncpy(subnets[num_subnets].gateway, gateway, 16);
    strncpy(subnets[num_subnets].dns, dns, 64);

    num_subnets++;
}

int main() {
    int i;

    for (i = 0; i < num_subnets; i++) {
        printf("Subnet %d:\n", i+1);
        printf("Name: %s\n", subnets[i].name);
        printf("IP: %s\n", subnets[i].ip);
        printf("Mask: %s\n", subnets[i].mask);
        printf("Gateway: %s\n", subnets[i].gateway);
        printf("DNS: %s\n", subnets[i].dns);
        printf("\n");
    }

    return 0;
}