//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 100

// Struct to hold subnet information
typedef struct {
    char name[20];
    int size;
    int first_ip;
    int last_ip;
} subnet;

// Function to initialize subnet struct
void init_subnet(subnet* s) {
    strcpy(s->name, "");
    s->size = 0;
    s->first_ip = 0;
    s->last_ip = 0;
}

// Function to print subnet information
void print_subnet(subnet s) {
    printf("Subnet name: %s\n", s.name);
    printf("Subnet size: %d\n", s.size);
    printf("First IP address: %d\n", s.first_ip);
    printf("Last IP address: %d\n", s.last_ip);
    printf("\n");
}

// Function to calculate subnet information given an IP address and subnet mask
void calculate_subnet(int ip, int mask, subnet* s) {
    int network_id = ip & mask;
    int broadcast_id = network_id + (int)pow(2, (int)log((double)mask) / (double)log(2)) - 1;
    int first_ip = network_id + 1;
    int last_ip = broadcast_id - 1;

    strcpy(s->name, "");
    sprintf(s->name, "Subnet %d", mask);
    s->size = (int)pow(2, (int)log((double)mask) / (double)log(2)) - 1;
    s->first_ip = first_ip;
    s->last_ip = last_ip;
}

int main() {
    int num_subnets;
    subnet subnets[MAX_SUBNETS];

    printf("Enter the number of subnets to calculate: ");
    scanf("%d", &num_subnets);

    for(int i = 0; i < num_subnets; i++) {
        printf("Enter the IP address and subnet mask for subnet %d:\n", i+1);
        int ip, mask;
        scanf("%d %d", &ip, &mask);
        calculate_subnet(ip, mask, &subnets[i]);
        printf("Subnet %d information:\n", i+1);
        print_subnet(subnets[i]);
    }

    return 0;
}