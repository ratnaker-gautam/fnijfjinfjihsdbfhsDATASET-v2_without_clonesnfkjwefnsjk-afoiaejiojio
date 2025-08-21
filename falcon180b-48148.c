//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

struct subnet {
    char name[MAX_SUBNET_SIZE];
    int mask;
    int num_hosts;
    int first_host;
    int last_host;
};

int main() {
    int num_subnets, i, j, k;
    struct subnet subnets[MAX_SUBNETS];

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    for (i = 0; i < num_subnets; i++) {
        printf("Enter the name of subnet %d: ", i + 1);
        scanf("%s", subnets[i].name);

        printf("Enter the subnet mask: ");
        scanf("%d", &subnets[i].mask);

        subnets[i].num_hosts = (int)pow(2, 32 - subnets[i].mask);
        subnets[i].first_host = 0;
        subnets[i].last_host = subnets[i].num_hosts - 1;
    }

    printf("\nSubnet Name\tSubnet Mask\tNumber of Hosts\tFirst Host\tLast Host\n");
    for (i = 0; i < num_subnets; i++) {
        printf("%s\t\t", subnets[i].name);
        for (j = 0; j < subnets[i].mask; j++) {
            if ((subnets[i].mask & (1 << j))!= 0) {
                printf("1");
            } else {
                printf("0");
            }
        }
        printf("\t\t%d\t\t%d\t\t%d\n", subnets[i].num_hosts, subnets[i].first_host, subnets[i].last_host);
    }

    return 0;
}