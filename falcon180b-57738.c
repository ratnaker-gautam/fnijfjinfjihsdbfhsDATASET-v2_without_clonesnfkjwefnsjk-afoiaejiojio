//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define MAX_SIZE 100
#define MAX_NUM_SUBNETS 1000

typedef struct {
    int num_subnets;
    int subnet_size;
    int host_size;
    int subnet_mask;
} SubnetConfig;

void calculate_subnet(int ip_address, int subnet_mask, int num_subnets, int *subnet_size, int *host_size) {
    int num_bits = 0;
    while (subnet_mask & 0x80) {
        num_bits++;
        subnet_mask <<= 1;
    }
    int subnet_size_log2 = log2(num_subnets);
    int host_size_log2 = num_bits - subnet_size_log2;
    *subnet_size = pow(2, subnet_size_log2);
    *host_size = pow(2, host_size_log2);
}

int main() {
    int num_subnets;
    int subnet_size;
    int host_size;
    int ip_address;
    int subnet_mask;
    int i;

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    if (num_subnets > MAX_NUM_SUBNETS) {
        printf("Error: Too many subnets!\n");
        return 1;
    }

    printf("Enter the IP address: ");
    scanf("%d.%d.%d.%d", &ip_address, &ip_address, &ip_address, &ip_address);

    printf("Enter the subnet mask: ");
    scanf("%d.%d.%d.%d", &subnet_mask, &subnet_mask, &subnet_mask, &subnet_mask);

    calculate_subnet(ip_address, subnet_mask, num_subnets, &subnet_size, &host_size);

    printf("Subnet size: %d\n", subnet_size);
    printf("Host size: %d\n", host_size);

    return 0;
}