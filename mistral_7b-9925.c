//MISTRAL-7B DATASET v1.0 Category: Subnet Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned int ip[4];
    unsigned int mask[4];
    unsigned int broadcast[4];
} Subnet;

void print_binary(unsigned int num) {
    int i;
    for (i = 32; i > 0; i--) {
        printf("%c", (num >> i) & 1 ? '1' : '0');
    }
    printf(" ");
}

void calculate_subnet_info(Subnet *subnet, unsigned int ip, unsigned int subnet_mask) {
    int i;

    for (i = 0; i < 4; i++) {
        subnet->ip[i] = ip & (~subnet_mask << (32 - (i + 1) * 8));
        subnet->mask[i] = subnet_mask >> (32 - (i + 1) * 8);

        // Broadcast address is calculated by adding the subnet mask to the subnet address
        subnet->broadcast[i] = subnet->ip[i] | subnet_mask;
    }
}

void print_subnet_info(const Subnet *subnet) {
    printf("IP Address: ");
    for (int i = 0; i < 4; i++) {
        printf("%u.", subnet->ip[i]);
    }
    printf("\n");

    printf("Subnet Mask: ");
    for (int i = 0; i < 4; i++) {
        printf("%u.", subnet->mask[i]);
    }
    printf("\n");

    printf("Network Address: ");
    for (int i = 0; i < 4; i++) {
        printf("%u.", subnet->ip[i]);
    }
    printf("\n");

    printf("Broadcast Address: ");
    for (int i = 0; i < 4; i++) {
        printf("%u.", subnet->broadcast[i]);
    }
    printf("\n");

    printf("Calculating binary representations:\n");

    printf("IP Address: ");
    for (int i = 0; i < 4; i++) {
        print_binary(subnet->ip[i]);
    }
    printf("\n");

    printf("Subnet Mask: ");
    for (int i = 0; i < 4; i++) {
        print_binary(subnet->mask[i]);
    }
    printf("\n");

    printf("Network Address: ");
    for (int i = 0; i < 4; i++) {
        print_binary(subnet->ip[i] & subnet->mask[i]);
    }
    printf("\n");

    printf("Broadcast Address: ");
    for (int i = 0; i < 4; i++) {
        print_binary(subnet->broadcast[i]);
    }
    printf("\n");
}

int main() {
    unsigned int ip = 192;
    unsigned int subnet_mask = 255; // 255.255.255.0

    Subnet subnet;

    calculate_subnet_info(&subnet, ip, subnet_mask);
    print_subnet_info(&subnet);

    return 0;
}