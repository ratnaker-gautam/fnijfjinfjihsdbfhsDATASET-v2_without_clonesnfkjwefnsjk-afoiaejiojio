//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_COUNT 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    char ip_address[MAX_SUBNET_SIZE];
    int subnet_size;
    int subnet_count;
} Subnet;

void print_subnet(Subnet subnet) {
    printf("Subnet Name: %s\n", subnet.name);
    printf("IP Address: %s\n", subnet.ip_address);
    printf("Subnet Size: %d\n", subnet.subnet_size);
    printf("Subnet Count: %d\n\n", subnet.subnet_count);
}

void add_subnet(Subnet *subnets, int count, char *name, char *ip_address, int size) {
    if (count >= MAX_SUBNET_COUNT) {
        printf("Error: Maximum subnet count reached.\n");
        return;
    }

    strncpy(subnets[count].name, name, MAX_SUBNET_SIZE);
    strncpy(subnets[count].ip_address, ip_address, MAX_SUBNET_SIZE);
    subnets[count].subnet_size = size;
    subnets[count].subnet_count = count + 1;

    count++;
}

int main() {
    Subnet subnets[MAX_SUBNET_COUNT];
    int count = 0;

    add_subnet(subnets, count, "Subnet 1", "192.168.0.0", 24);
    add_subnet(subnets, count, "Subnet 2", "192.168.1.0", 24);
    add_subnet(subnets, count, "Subnet 3", "192.168.2.0", 24);

    printf("Subnet List:\n");
    for (int i = 0; i < count; i++) {
        print_subnet(subnets[i]);
    }

    return 0;
}