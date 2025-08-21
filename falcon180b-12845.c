//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 32
#define MAX_SUBNET_SIZE 32
#define MAX_IP_OCTETS 4

typedef struct {
    char *name;
    int num_subnets;
    int subnet_size;
    char subnets[MAX_SUBNETS][MAX_SUBNET_SIZE];
} Subnet;

void subnet_calculator(int num_hosts, int subnet_size, Subnet *subnet);

int main() {
    int num_hosts, subnet_size;
    Subnet subnet;

    printf("Enter the number of hosts: ");
    scanf("%d", &num_hosts);

    printf("Enter the subnet size: ");
    scanf("%d", &subnet_size);

    subnet_calculator(num_hosts, subnet_size, &subnet);

    printf("Subnet Name: %s\n", subnet.name);
    printf("Number of Subnets: %d\n", subnet.num_subnets);
    printf("Subnet Size: %d\n", subnet.subnet_size);

    for (int i = 0; i < subnet.num_subnets; i++) {
        printf("Subnet %d: %s\n", i+1, subnet.subnets[i]);
    }

    return 0;
}

void subnet_calculator(int num_hosts, int subnet_size, Subnet *subnet) {
    int num_subnets = (int) ceil((double) num_hosts / (double) subnet_size);
    int subnet_mask = (int) pow(2, (double) subnet_size) - 1;

    char subnet_name[MAX_IP_OCTETS * 2 + 1];
    sprintf(subnet_name, "192.168.%d.0", num_subnets);

    strcpy(subnet->name, subnet_name);
    subnet->num_subnets = num_subnets;
    subnet->subnet_size = subnet_size;

    for (int i = 0; i < num_subnets; i++) {
        int octet1 = (i / 256) + 1;
        int octet2 = (i % 256) + 1;
        int octet3 = (octet1 % 256) + 1;
        int octet4 = (octet2 % 256) + 1;

        sprintf(subnet->subnets[i], "%d.%d.%d.%d", octet1, octet2, octet3, octet4);
    }
}