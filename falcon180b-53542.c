//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 32
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK_LENGTH 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    int num_hosts;
    int mask_length;
    int subnet_id;
} Subnet;

void generate_subnets(int num_subnets, int num_hosts, int mask_length) {
    int i, j, k;
    int subnet_size = (int)pow(2, mask_length) - 2; // -2 for network and broadcast addresses
    Subnet subnets[MAX_SUBNETS];

    for (i = 0; i < num_subnets; i++) {
        subnets[i].num_hosts = num_hosts;
        subnets[i].mask_length = mask_length;
        subnets[i].subnet_id = i;

        for (j = 0; j < subnet_size; j++) {
            sprintf(subnets[i].name, "Subnet %d.%d.%d.%d", i, j >> 8, (j >> 4) & 0xF, j & 0xF);
        }
    }

    printf("Subnet Name\tSubnet ID\tSubnet Mask\t# of Hosts\n");
    for (i = 0; i < num_subnets; i++) {
        for (j = 0; j < subnet_size; j++) {
            printf("%s\t%d\t", subnets[i].name, subnets[i].subnet_id);
            for (k = 0; k < mask_length; k++) {
                printf("%d", (subnets[i].mask_length >> k) & 1);
            }
            printf("\t%d\n", subnets[i].num_hosts);
        }
    }
}

int main() {
    int num_subnets, num_hosts, mask_length;

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    printf("Enter the number of hosts per subnet: ");
    scanf("%d", &num_hosts);

    printf("Enter the subnet mask length (in bits): ");
    scanf("%d", &mask_length);

    if (mask_length > MAX_SUBNET_MASK_LENGTH || mask_length < 1) {
        printf("Invalid subnet mask length.\n");
        return 1;
    }

    generate_subnets(num_subnets, num_hosts, mask_length);

    return 0;
}