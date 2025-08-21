//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASKS 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_MASKS];
    int num_hosts;
} Subnet;

void create_subnet(Subnet *subnet, char *ip, int mask) {
    strcpy(subnet->name, ip);
    sprintf(subnet->mask, "%d.%d.%d.%d", (ip[0] & 0xFF), (ip[1] & 0xFF), (ip[2] & 0xFF), (ip[3] & 0xFF));
    subnet->num_hosts = (int) pow(2, (32 - mask));
}

void print_subnet(Subnet subnet) {
    printf("Subnet Name: %s\n", subnet.name);
    printf("Subnet Mask: %s\n", subnet.mask);
    printf("Number of Hosts: %d\n\n", subnet.num_hosts);
}

int main() {
    int num_subnets, i;
    Subnet subnets[MAX_SUBNETS];

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    printf("Enter the IP addresses and subnet masks for each subnet:\n");

    for (i = 0; i < num_subnets; i++) {
        char ip[MAX_SUBNET_SIZE];
        int mask;

        printf("Subnet %d:\n", i+1);
        printf("IP Address: ");
        scanf("%s", ip);
        printf("Subnet Mask: ");
        scanf("%d", &mask);

        create_subnet(&subnets[i], ip, mask);
    }

    printf("\nSubnet Information:\n");

    for (i = 0; i < num_subnets; i++) {
        print_subnet(subnets[i]);
    }

    return 0;
}