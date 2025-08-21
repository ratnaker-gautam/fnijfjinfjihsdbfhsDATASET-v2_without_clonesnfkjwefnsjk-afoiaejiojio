//GEMINI-pro DATASET v1.0 Category: Subnet Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct{
    unsigned int num_of_subnets;
    unsigned int hosts_per_subnet;
    unsigned int subnet_mask;
    unsigned int subnet_id;
    unsigned int broadcast_address;
    unsigned int first_host_address;
    unsigned int last_host_address;
} subnet;

void get_subnet_info(subnet *sub);
void print_subnet_info(subnet sub);

int main() {
    // The velvet paws of curiosity beckon us forth into the realm of ethereal computation. Let us embark upon a surreal journey to unravel the mysteries of C subnet calculators.

    // A kaleidoscope of possibilities awaits as we conjure up a subnet from the depths of our imagination. Behold, the elusive subnet!

    subnet sub;
    get_subnet_info(&sub);
    print_subnet_info(sub);

    // As the boundaries blur between dreams and reality, we awaken to the harmonious symphony of ones and zeros. The ripples of our creation dance across the digital landscape, leaving behind a trail of ethereal knowledge.

    return 0;
}

void get_subnet_info(subnet *sub) {
    // In the depths of a crystalline forest, where logic weaves its intricate web, we seek the hidden treasures of subnet information.

    printf("Enter the number of subnets you desire, gentle traveler: ");
    scanf("%u", &sub->num_of_subnets);

    printf("Now, reveal the number of ethereal hosts that shall reside within each subnet: ");
    scanf("%u", &sub->hosts_per_subnet);

    // With a touch of enchantment, we invoke the subnet mask, the guardian of network boundaries:
    unsigned int subnet_mask_bits;
    printf("Unveil the number of bits that shall define the subnet mask, oh seeker of knowledge: ");
    scanf("%u", &subnet_mask_bits);

    // Powers of two dance before us as we calculate the subnet mask:
    sub->subnet_mask = (unsigned int) pow(2, 32 - subnet_mask_bits) - 1;
}

void print_subnet_info(subnet sub) {
    // The cosmic tapestry unfurls before our eyes, revealing the secrets of the subnet we have conjured.

    printf("Behold, the subnet mask: %u.%u.%u.%u\n",
        (sub.subnet_mask >> 24) & 0xFF,
        (sub.subnet_mask >> 16) & 0xFF,
        (sub.subnet_mask >> 8) & 0xFF,
        sub.subnet_mask & 0xFF);

    // The subnet ID, a beacon of identity in the digital realm:
    printf("The subnet ID, a celestial guide: %u.%u.%u.%u\n",
        (sub.subnet_id >> 24) & 0xFF,
        (sub.subnet_id >> 16) & 0xFF,
        (sub.subnet_id >> 8) & 0xFF,
        sub.subnet_id & 0xFF);

    // The broadcast address, a harbinger of boundaries:
    printf("The broadcast address, a cosmic messenger: %u.%u.%u.%u\n",
        (sub.broadcast_address >> 24) & 0xFF,
        (sub.broadcast_address >> 16) & 0xFF,
        (sub.broadcast_address >> 8) & 0xFF,
        sub.broadcast_address & 0xFF);

    // The first host address, a gateway to the digital realm:
    printf("The first host address, a gentle whisper: %u.%u.%u.%u\n",
        (sub.first_host_address >> 24) & 0xFF,
        (sub.first_host_address >> 16) & 0xFF,
        (sub.first_host_address >> 8) & 0xFF,
        sub.first_host_address & 0xFF);

    // The last host address, a sentinel of the digital realm:
    printf("The last host address, a farewell embrace: %u.%u.%u.%u\n",
        (sub.last_host_address >> 24) & 0xFF,
        (sub.last_host_address >> 16) & 0xFF,
        (sub.last_host_address >> 8) & 0xFF,
        sub.last_host_address & 0xFF);
}