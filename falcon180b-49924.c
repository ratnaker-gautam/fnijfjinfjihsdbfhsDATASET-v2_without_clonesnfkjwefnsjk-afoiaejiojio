//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32

struct subnet {
    char name[MAX_SUBNET_SIZE];
    int size;
    int num_hosts;
    int first_host;
    int last_host;
};

void print_subnet(struct subnet *s) {
    printf("Subnet name: %s\n", s->name);
    printf("Subnet size: %d\n", s->size);
    printf("Number of hosts: %d\n", s->num_hosts);
    printf("First host: %d\n", s->first_host);
    printf("Last host: %d\n", s->last_host);
    printf("\n");
}

int main() {
    int num_subnets;
    struct subnet subnets[MAX_SUBNETS];

    printf("Enter the number of subnets to calculate: ");
    scanf("%d", &num_subnets);

    for (int i = 0; i < num_subnets; i++) {
        printf("Enter subnet %d:\n", i + 1);
        printf("Subnet name: ");
        scanf("%s", subnets[i].name);
        printf("Subnet size: ");
        scanf("%d", &subnets[i].size);

        subnets[i].num_hosts = (int)pow(2, subnets[i].size) - 2;
        subnets[i].first_host = 1;
        subnets[i].last_host = subnets[i].num_hosts;
    }

    printf("Subnet calculations:\n");
    for (int i = 0; i < num_subnets; i++) {
        print_subnet(&subnets[i]);
    }

    return 0;
}