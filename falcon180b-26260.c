//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    char ip[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_SIZE];
} subnet_t;

void add_subnet(subnet_t *subnets, int count, char *name, char *ip, char *mask) {
    if (count >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[count].name, name, MAX_SUBNET_SIZE);
    strncpy(subnets[count].ip, ip, MAX_SUBNET_SIZE);
    strncpy(subnets[count].mask, mask, MAX_SUBNET_SIZE);

    count++;
}

void print_subnets(subnet_t *subnets, int count) {
    printf("Subnets:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s\nIP: %s\nMask: %s\n", subnets[i].name, subnets[i].ip, subnets[i].mask);
    }
}

int main() {
    subnet_t subnets[MAX_SUBNETS];
    int count = 0;

    char name[MAX_SUBNET_SIZE];
    char ip[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_SIZE];

    while (count < MAX_SUBNETS) {
        printf("Enter subnet name (leave blank to finish): ");
        fgets(name, MAX_SUBNET_SIZE, stdin);

        if (name[0] == '\0') {
            break;
        }

        printf("Enter subnet IP address: ");
        fgets(ip, MAX_SUBNET_SIZE, stdin);

        printf("Enter subnet mask: ");
        fgets(mask, MAX_SUBNET_SIZE, stdin);

        add_subnet(subnets, count, name, ip, mask);
    }

    print_subnets(subnets, count);

    return 0;
}