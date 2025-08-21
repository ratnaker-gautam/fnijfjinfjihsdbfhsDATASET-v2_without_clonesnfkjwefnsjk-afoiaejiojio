//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32

struct subnet {
    char name[MAX_SUBNET_SIZE];
    char ip[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_SIZE];
    int num_hosts;
};

int num_subnets = 0;
struct subnet subnets[MAX_SUBNETS];

void add_subnet(char* name, char* ip, char* mask, int num_hosts) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strcpy(subnets[num_subnets].name, name);
    strcpy(subnets[num_subnets].ip, ip);
    strcpy(subnets[num_subnets].mask, mask);
    subnets[num_subnets].num_hosts = num_hosts;

    num_subnets++;
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s (%s) - %d hosts\n", subnets[i].name, subnets[i].ip, subnets[i].num_hosts);
    }
}

int main() {
    int choice;

    do {
        printf("\nSubnet Calculator\n");
        printf("1. Add subnet\n");
        printf("2. Print subnets\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[MAX_SUBNET_SIZE];
            char ip[MAX_SUBNET_SIZE];
            char mask[MAX_SUBNET_SIZE];
            int num_hosts;

            printf("Enter subnet name: ");
            scanf("%s", name);

            printf("Enter subnet IP address: ");
            scanf("%s", ip);

            printf("Enter subnet mask: ");
            scanf("%s", mask);

            printf("Enter number of hosts: ");
            scanf("%d", &num_hosts);

            add_subnet(name, ip, mask, num_hosts);
            break;

        case 2:
            print_subnets();
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    } while (1);

    return 0;
}