//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 256

struct subnet {
    int size;
    int hosts;
    int mask;
    char *name;
};

int main() {
    int num_subnets = 0;
    struct subnet subnets[MAX_SUBNETS];

    // Initialize the first subnet
    subnets[num_subnets].size = 8;
    subnets[num_subnets].hosts = 254;
    subnets[num_subnets].mask = 0xffffff00;
    subnets[num_subnets].name = "192.168.0.0/24";
    num_subnets++;

    // Initialize the second subnet
    subnets[num_subnets].size = 16;
    subnets[num_subnets].hosts = 254;
    subnets[num_subnets].mask = 0xffff0000;
    subnets[num_subnets].name = "192.168.0.0/16";
    num_subnets++;

    // Initialize the third subnet
    subnets[num_subnets].size = 24;
    subnets[num_subnets].hosts = 254;
    subnets[num_subnets].mask = 0xff000000;
    subnets[num_subnets].name = "192.168.0.0/8";
    num_subnets++;

    // Calculate the number of hosts for each subnet
    for (int i = 0; i < num_subnets; i++) {
        int num_hosts = subnets[i].hosts;
        int num_subnet_bits = subnets[i].size;
        int num_network_bits = 32 - num_subnet_bits;
        int num_networks = (int) pow(2, num_network_bits);
        subnets[i].hosts = num_hosts / num_networks;
    }

    // Print the subnet information
    printf("Subnet\tSize\tHosts\tMask\tName\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s\t%d\t%d\t%s\t%s\n", "", subnets[i].size, subnets[i].hosts, "", subnets[i].name);
    }

    return 0;
}