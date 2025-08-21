//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int main() {
    int num_subnets;
    int host_bits;
    int subnet_bits;
    int subnet_mask;
    int network_address;
    int first_host;
    int last_host;
    int current_host;
    char input[100];

    printf("Welcome to the Happy Subnet Calculator! \n");
    printf("Please enter the number of subnets you want to create: ");
    scanf("%d", &num_subnets);

    printf("Great! Now let's figure out how many bits we need for the subnet mask. \n");
    printf("Enter the number of hosts per subnet: ");
    scanf("%d", &host_bits);

    subnet_bits = 32 - host_bits;

    printf("We need %d bits for the subnet mask. \n", subnet_bits);

    printf("Now let's calculate the subnet mask. \n");
    subnet_mask = (int) pow(2, subnet_bits) - 1;

    printf("The subnet mask is: %d.%d.%d.%d \n", (subnet_mask >> 24) & 0xFF, (subnet_mask >> 16) & 0xFF, (subnet_mask >> 8) & 0xFF, subnet_mask & 0xFF);

    printf("Now let's calculate the network address for the first subnet. \n");
    network_address = (int) pow(2, 32 - subnet_bits) - 1;

    printf("The network address for the first subnet is: %d.%d.%d.%d \n", (network_address >> 24) & 0xFF, (network_address >> 16) & 0xFF, (network_address >> 8) & 0xFF, network_address & 0xFF);

    printf("Now let's calculate the first host address for the first subnet. \n");
    first_host = network_address + 1;

    printf("The first host address for the first subnet is: %d.%d.%d.%d \n", (first_host >> 24) & 0xFF, (first_host >> 16) & 0xFF, (first_host >> 8) & 0xFF, first_host & 0xFF);

    printf("Now let's calculate the last host address for the first subnet. \n");
    last_host = network_address + pow(2, host_bits) - 2;

    printf("The last host address for the first subnet is: %d.%d.%d.%d \n", (last_host >> 24) & 0xFF, (last_host >> 16) & 0xFF, (last_host >> 8) & 0xFF, last_host & 0xFF);

    printf("Now let's calculate the broadcast address for the first subnet. \n");
    current_host = last_host + 1;

    while (current_host!= network_address) {
        printf("%d.%d.%d.%d ", (current_host >> 24) & 0xFF, (current_host >> 16) & 0xFF, (current_host >> 8) & 0xFF, current_host & 0xFF);
        current_host--;
    }

    printf("\n");

    return 0;
}