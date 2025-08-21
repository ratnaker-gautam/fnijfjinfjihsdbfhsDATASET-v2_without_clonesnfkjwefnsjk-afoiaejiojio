//MISTRAL-7B DATASET v1.0 Category: Subnet Calculator ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    unsigned int ip[4];
    unsigned int subnet_mask[4];
} ip_subnet;

void print_binary(unsigned int num) {
    int i;
    for (i = 32; i > 0; i--) {
        printf("%c%d", i & num ? '1' : '0', i >> 5);
    }
    printf("\n");
}

ip_subnet calculate_subnet(unsigned int ip, unsigned int mask) {
    ip_subnet subnet;
    int i;

    // Copy input
    for (i = 0; i < 4; i++) {
        subnet.ip[i] = ip & (0xFFFFFFFF << (32 - 8 * i));
        subnet.subnet_mask[i] = mask & (0xFFFFFFFF << (32 - 8 * i));
    }

    // Calculate subnet address and broadcast address
    for (i = 0; i < 4; i++) {
        subnet.ip[i] &= ~(subnet.subnet_mask[i]);
        subnet.ip[i] |= (subnet.subnet_mask[i] >> 1);
        subnet.ip[i] &= ~(subnet.subnet_mask[i] >> 1);

        // Print binary representation
        print_binary(subnet.ip[i]);
        printf(" Subnet Address: ");
        print_binary(subnet.subnet_mask[i]);
        printf(" Mask\n");
        print_binary(subnet.ip[i] + subnet.subnet_mask[i] - subnet.subnet_mask[i] >> 1);
        printf(" Broadcast Address: ");
    }

    return subnet;
}

int main() {
    ip_subnet subnet;
    unsigned int ip = 192, mask = 255, i;

    // Call subnet calculator function
    subnet = calculate_subnet(ip, mask);

    // Print results
    printf("IP Address: ");
    for (i = 0; i < 4; i++) {
        printf("%d.", subnet.ip[i]);
    }
    printf("\nSubnet Mask: ");
    for (i = 0; i < 4; i++) {
        printf("%d.", subnet.subnet_mask[i]);
    }
    printf("\n");

    // Romeo and Juliet style printing
    printf("\nOh, star-crossed subnet,\n"
           "Where IP and mask are doomed to part,\n"
           "But by the hand of fate, in calculation bound,\n"
           "Subnet address and broadcast address shall be found!\n");

    printf("Subnet Address: ");
    for (i = 0; i < 4; i++) {
        printf("%d.", subnet.ip[i]);
    }
    printf("\n");

    printf("Broadcast Address: ");
    for (i = 0; i < 4; i++) {
        printf("%d.", subnet.ip[i] + subnet.subnet_mask[i] - subnet.subnet_mask[i] >> 1);
    }
    printf("\n");

    return 0;
}