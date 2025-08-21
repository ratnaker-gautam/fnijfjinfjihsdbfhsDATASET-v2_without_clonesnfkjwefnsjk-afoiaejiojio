//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

typedef struct {
    char* name;
    int size;
    int mask;
    int num_hosts;
    int num_subnets;
    int first_host;
    int last_host;
    int broadcast;
    int network;
} Subnet;

void generate_subnets(int num_subnets, int size, int mask, Subnet* subnets) {
    int i, j, k;
    char* subnet_name;
    int subnet_size;
    int subnet_mask;

    for (i = 0; i < num_subnets; i++) {
        subnet_name = malloc(MAX_SUBNET_SIZE);
        subnet_size = rand() % (size - 2) + 2;
        subnet_mask = rand() % (MAX_SUBNET_MASK - 1) + 1;

        sprintf(subnet_name, "Subnet %d", i + 1);
        subnets[i].name = subnet_name;
        subnets[i].size = subnet_size;
        subnets[i].mask = subnet_mask;
        subnets[i].num_hosts = (int)pow(2, subnet_size - subnet_mask);
        subnets[i].num_subnets = (int)pow(2, subnet_mask);
        subnets[i].first_host = (int)pow(2, subnet_mask - 1) + 1;
        subnets[i].last_host = (int)pow(2, subnet_size - 1) - 1;
        subnets[i].broadcast = (int)pow(2, subnet_size - 1) - (int)pow(2, subnet_mask - 1);
        subnets[i].network = (int)pow(2, subnet_mask - 1) - 1;
    }
}

void print_subnets(Subnet* subnets, int num_subnets) {
    int i;

    for (i = 0; i < num_subnets; i++) {
        printf("Subnet %d:\n", i + 1);
        printf("Name: %s\n", subnets[i].name);
        printf("Size: %d\n", subnets[i].size);
        printf("Mask: %d\n", subnets[i].mask);
        printf("Number of hosts: %d\n", subnets[i].num_hosts);
        printf("Number of subnets: %d\n", subnets[i].num_subnets);
        printf("First host: %d\n", subnets[i].first_host);
        printf("Last host: %d\n", subnets[i].last_host);
        printf("Broadcast: %d\n", subnets[i].broadcast);
        printf("Network: %d\n\n", subnets[i].network);
    }
}

int main() {
    int num_subnets, size, mask;
    Subnet subnets[MAX_SUBNETS];

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    printf("Enter the size of the network: ");
    scanf("%d", &size);

    printf("Enter the subnet mask: ");
    scanf("%d", &mask);

    generate_subnets(num_subnets, size, mask, subnets);
    print_subnets(subnets, num_subnets);

    return 0;
}