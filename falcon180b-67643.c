//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK 32

typedef struct {
    char name[64];
    int size;
    int mask;
} Subnet;

void add_subnet(Subnet *subnets, int num_subnets, char *name, int size, int mask) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[num_subnets].name, name, sizeof(subnets[num_subnets].name));
    subnets[num_subnets].size = size;
    subnets[num_subnets].mask = mask;

    num_subnets++;
}

void display_subnets(Subnet *subnets, int num_subnets) {
    printf("Subnets:\n");

    for (int i = 0; i < num_subnets; i++) {
        printf("%s (%d hosts)\n", subnets[i].name, (int)pow(2, subnets[i].size) - 2);
    }
}

void calculate_subnets(char *ip_address, int num_subnets, Subnet *subnets) {
    int i = 0;

    while (i < num_subnets) {
        int size = 0;
        int mask = 0;

        while (size < MAX_SUBNET_SIZE && mask < MAX_SUBNET_MASK) {
            if (ip_address[i] == '.') {
                size++;
                mask += 8;
            } else {
                int digit = ip_address[i] - '0';

                if (digit < 0 || digit > 9) {
                    printf("Error: Invalid IP address.\n");
                    exit(1);
                }

                mask += digit * 8;
                i++;
            }
        }

        if (size >= MAX_SUBNET_SIZE || mask >= MAX_SUBNET_MASK) {
            printf("Error: Subnet size or mask too large.\n");
            exit(1);
        }

        add_subnet(subnets, num_subnets, ip_address, size, mask);
    }
}

int main() {
    char ip_address[64];
    int num_subnets;

    printf("Enter IP address: ");
    scanf("%s", ip_address);

    printf("Enter number of subnets: ");
    scanf("%d", &num_subnets);

    Subnet subnets[MAX_SUBNETS];
    memset(subnets, 0, sizeof(subnets));

    calculate_subnets(ip_address, num_subnets, subnets);
    display_subnets(subnets, num_subnets);

    return 0;
}