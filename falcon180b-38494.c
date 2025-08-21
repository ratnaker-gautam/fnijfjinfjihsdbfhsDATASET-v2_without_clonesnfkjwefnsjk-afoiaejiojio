//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 32

typedef struct {
    char *name;
    int num_hosts;
    int num_subnets;
    int mask;
    int subnet_size;
} Subnet;

void print_subnet(Subnet *subnet) {
    printf("Subnet name: %s\n", subnet->name);
    printf("Number of hosts: %d\n", subnet->num_hosts);
    printf("Number of subnets: %d\n", subnet->num_subnets);
    printf("Subnet mask: %d.%d.%d.%d\n", (subnet->mask >> 24) & 0xff, (subnet->mask >> 16) & 0xff, (subnet->mask >> 8) & 0xff, subnet->mask & 0xff);
    printf("Subnet size: %d\n", subnet->subnet_size);
}

int main() {
    Subnet subnets[MAX_SUBNETS];
    int num_subnets = 0;
    char input[1024];
    char *token;

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    for (int i = 0; i < num_subnets; i++) {
        printf("Enter the name of subnet %d: ", i + 1);
        scanf("%s", subnets[i].name);

        printf("Enter the number of hosts in subnet %s: ", subnets[i].name);
        scanf("%d", &subnets[i].num_hosts);

        printf("Enter the number of subnets in %s: ", subnets[i].name);
        scanf("%d", &subnets[i].num_subnets);

        printf("Enter the subnet mask for %s (in dotted decimal notation): ", subnets[i].name);
        scanf("%s", input);
        subnets[i].mask = inet_addr(input);

        if (subnets[i].num_hosts > (32 - subnets[i].num_subnets)) {
            printf("Error: not enough hosts in subnet %s\n", subnets[i].name);
            return 1;
        }

        subnets[i].subnet_size = pow(2, subnets[i].num_subnets);
    }

    for (int i = 0; i < num_subnets; i++) {
        print_subnet(&subnets[i]);
    }

    return 0;
}