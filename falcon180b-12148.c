//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SUBNETS 1000

typedef struct subnet {
    char name[20];
    int num_hosts;
    int subnet_mask;
} Subnet;

void create_subnet(Subnet *subnet, int num_hosts, int subnet_mask) {
    subnet->num_hosts = num_hosts;
    subnet->subnet_mask = subnet_mask;
    strcpy(subnet->name, "Subnet");
    int i;
    for (i = 0; i < num_hosts; i++) {
        sprintf(&subnet->name[strlen(subnet->name)], "%d", i + 1);
    }
}

void print_subnet(Subnet subnet) {
    printf("Name: %s\n", subnet.name);
    printf("Number of hosts: %d\n", subnet.num_hosts);
    printf("Subnet mask: %d.%d.%d.%d\n", (subnet.subnet_mask >> 24) & 0xFF, (subnet.subnet_mask >> 16) & 0xFF, (subnet.subnet_mask >> 8) & 0xFF, subnet.subnet_mask & 0xFF);
}

int main() {
    int num_subnets;
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    Subnet subnets[num_subnets];

    int i;
    for (i = 0; i < num_subnets; i++) {
        printf("Enter the number of hosts for subnet %d: ", i + 1);
        scanf("%d", &subnets[i].num_hosts);

        printf("Enter the subnet mask for subnet %d (e.g. 255.255.255.0): ", i + 1);
        scanf("%d.%d.%d.%d", &subnets[i].subnet_mask);

        create_subnet(&subnets[i], subnets[i].num_hosts, subnets[i].subnet_mask);
    }

    printf("Subnets:\n");
    for (i = 0; i < num_subnets; i++) {
        print_subnet(subnets[i]);
    }

    return 0;
}