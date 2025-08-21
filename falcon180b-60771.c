//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

struct subnet {
    char name[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_MASK];
    int num_hosts;
};

void add_subnet(struct subnet *subnets, int num_subnets, char *name, char *mask, int num_hosts) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        exit(1);
    }

    strncpy(subnets[num_subnets].name, name, MAX_SUBNET_SIZE);
    strncpy(subnets[num_subnets].mask, mask, MAX_SUBNET_MASK);
    subnets[num_subnets].num_hosts = num_hosts;

    num_subnets++;
}

void print_subnets(struct subnet *subnets, int num_subnets) {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s (%s) - %d hosts\n", subnets[i].name, subnets[i].mask, subnets[i].num_hosts);
    }
}

int main() {
    char input[MAX_SUBNET_SIZE + MAX_SUBNET_MASK + 1];
    int num_subnets = 0;
    struct subnet subnets[MAX_SUBNETS];

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        if (num_subnets >= MAX_SUBNETS) {
            printf("Error: Maximum number of subnets reached.\n");
            exit(1);
        }

        char *name = strtok(input, " ");
        char *mask = strtok(NULL, " ");

        if (name == NULL || mask == NULL) {
            printf("Error: Invalid input.\n");
            exit(1);
        }

        int num_hosts = 0;
        for (int i = 0; i < strlen(mask); i++) {
            if (mask[i] == '1') {
                num_hosts++;
            }
        }

        add_subnet(subnets, num_subnets, name, mask, num_hosts);
        num_subnets++;
    }

    print_subnets(subnets, num_subnets);

    return 0;
}