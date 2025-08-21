//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    int num_bits;
    int num_subnets;
    int subnet_mask;
    int first_ip;
    int last_ip;
} subnet_t;

void generate_subnets(int num_bits, int num_subnets, subnet_t *subnets) {
    int i, j;
    int subnet_size = pow(2, num_bits) / num_subnets;
    int subnet_start_ip = (pow(2, num_bits) - (num_subnets * subnet_size)) / subnet_size;

    for (i = 0; i < num_subnets; i++) {
        subnets[i].num_bits = num_bits;
        subnets[i].num_subnets = num_subnets;
        subnets[i].subnet_mask = (int)pow(2, num_bits) - 1;
        subnets[i].first_ip = subnet_start_ip + (i * subnet_size);
        subnets[i].last_ip = subnets[i].first_ip + subnet_size - 1;
    }
}

void print_subnets(subnet_t *subnets, int num_subnets) {
    int i;

    for (i = 0; i < num_subnets; i++) {
        printf("Subnet %d:\n", i + 1);
        printf("Number of bits: %d\n", subnets[i].num_bits);
        printf("Number of subnets: %d\n", subnets[i].num_subnets);
        printf("Subnet mask: %d.%d.%d.%d\n", (subnets[i].subnet_mask >> 24) & 0xFF, (subnets[i].subnet_mask >> 16) & 0xFF, (subnets[i].subnet_mask >> 8) & 0xFF, subnets[i].subnet_mask & 0xFF);
        printf("First IP: %d.%d.%d.%d\n", (subnets[i].first_ip >> 24) & 0xFF, (subnets[i].first_ip >> 16) & 0xFF, (subnets[i].first_ip >> 8) & 0xFF, subnets[i].first_ip & 0xFF);
        printf("Last IP: %d.%d.%d.%d\n\n", (subnets[i].last_ip >> 24) & 0xFF, (subnets[i].last_ip >> 16) & 0xFF, (subnets[i].last_ip >> 8) & 0xFF, subnets[i].last_ip & 0xFF);
    }
}

int main() {
    int num_bits, num_subnets;
    subnet_t *subnets;

    printf("Enter the number of bits: ");
    scanf("%d", &num_bits);

    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);

    subnets = (subnet_t *)malloc(num_subnets * sizeof(subnet_t));

    generate_subnets(num_bits, num_subnets, subnets);
    print_subnets(subnets, num_subnets);

    free(subnets);

    return 0;
}