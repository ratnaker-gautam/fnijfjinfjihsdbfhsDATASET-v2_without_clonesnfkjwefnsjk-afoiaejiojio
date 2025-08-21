//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: Romeo and Juliet
// A tale of two subnets, each yearning for connection,
// Yet ever thwarted by the whims of fate's derision.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Define the lovers' masks, hiding their true nature.
#define ROMEO_MASK 0xFFFFFFFF
#define JULIET_MASK 0xFFFFFFFF

// Declare the star-crossed subnets.
struct subnet {
    char name[20];
    unsigned int address;
    unsigned int mask;
    unsigned int cidr;
};

// Create our star-crossed lovers, Romeo and Juliet.
struct subnet romeo = {"Romeo", 0x10203040, ROMEO_MASK, 32};
struct subnet juliet = {"Juliet", 0x0A0B0C0D, JULIET_MASK, 32};

// A function to print a subnet's details.
void print_subnet(struct subnet subnet) {
    printf("%s: %s/%d\n", subnet.name, inet_ntoa(subnet.address), subnet.cidr);
}

// A function to calculate the greatest common divisor (GCD) of two numbers.
unsigned int gcd(unsigned int a, unsigned int b) {
    if (a == 0) {
        return b;
    }

    if (b == 0) {
        return a;
    }

    if (a == b) {
        return a;
    }

    if (a > b) {
        return gcd(a % b, b);
    } else {
        return gcd(a, b % a);
    }
}

// A function to calculate the least common multiple (LCM) of two numbers.
unsigned int lcm(unsigned int a, unsigned int b) {
    return (a * b) / gcd(a, b);
}

// A function to calculate the network address of a subnet.
unsigned int network_address(struct subnet subnet) {
    return subnet.address & subnet.mask;
}

// A function to calculate the broadcast address of a subnet.
unsigned int broadcast_address(struct subnet subnet) {
    return network_address(subnet) | ~subnet.mask;
}

// A function to calculate the number of hosts in a subnet.
unsigned int num_hosts(struct subnet subnet) {
    return pow(2, (32 - subnet.cidr)) - 2;
}

// A function to calculate the subnet mask of a subnet.
unsigned int subnet_mask(unsigned int cidr) {
    return ROMEO_MASK << (32 - cidr);
}

// A function to check if two subnets overlap.
int overlap(struct subnet subnet1, struct subnet subnet2) {
    return (network_address(subnet1) >= network_address(subnet2) && network_address(subnet1) <= broadcast_address(subnet2)) ||
           (network_address(subnet2) >= network_address(subnet1) && network_address(subnet2) <= broadcast_address(subnet1));
}

// A function to find the common subnet of two overlapping subnets.
struct subnet common_subnet(struct subnet subnet1, struct subnet subnet2) {
    struct subnet common;

    common.address = network_address(subnet1);
    common.mask = subnet_mask(lcm(subnet1.cidr, subnet2.cidr));
    common.cidr = 32 - log2(common.mask);
    strcpy(common.name, "Common Subnet");

    return common;
}

// A function to find the first available subnet of a given size within a larger subnet.
struct subnet first_available_subnet(struct subnet larger, struct subnet smaller) {
    struct subnet available;

    available.cidr = smaller.cidr;
    available.mask = subnet_mask(available.cidr);
    available.address = network_address(larger) + 1;

    while (overlap(available, larger)) {
        available.address += pow(2, (32 - available.cidr));
    }

    strcpy(available.name, "First Available Subnet");

    return available;
}

int main() {
    printf("Romeo and Juliet, a tale of love and loss,\n");
    printf("Of subnets yearning, their paths forever crossed.\n");

    print_subnet(romeo);
    print_subnet(juliet);

    if (!overlap(romeo, juliet)) {
        printf("Alas, their love is thwarted, no common ground to share,\n");
        printf("Their subnets distant, a fate beyond compare.\n");
    } else {
        printf("But fate has smiled upon them, a common bond they find,\n");
        struct subnet common = common_subnet(romeo, juliet);
        printf("A subnet where their love may intertwine, a space for them combined.\n");
        print_subnet(common);
    }

    struct subnet available = first_available_subnet(romeo, juliet);
    printf("Yet Romeo seeks a home, within his Juliet's domain,\n");
    printf("A subnet where his love may roam, a haven he can gain.\n");
    print_subnet(available);

    printf("And so, the lovers' tale is told, of love and longing deep,\n");
    printf("Of subnets that divide and bind, a bittersweet love to keep.\n");

    return 0;
}