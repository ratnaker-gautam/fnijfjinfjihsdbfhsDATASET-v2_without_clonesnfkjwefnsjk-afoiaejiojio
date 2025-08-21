//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32

struct subnet {
    char name[MAX_SUBNET_SIZE];
    int size;
    int mask;
};

void print_subnet(struct subnet *s) {
    printf("Subnet Name: %s\n", s->name);
    printf("Subnet Size: %d\n", s->size);
    printf("Subnet Mask: %d\n", s->mask);
}

int calculate_subnet(int ip, int subnet_size) {
    int subnet_mask = (int)pow(2, subnet_size) - 1;
    int subnet_num = (ip & subnet_mask) >> (32 - subnet_size);
    return subnet_num;
}

int main() {
    int num_subnets, i;
    struct subnet subnets[MAX_SUBNETS];
    
    printf("Enter the number of subnets: ");
    scanf("%d", &num_subnets);
    
    for(i = 0; i < num_subnets; i++) {
        printf("Enter the subnet name (max %d characters): ", MAX_SUBNET_SIZE - 1);
        scanf("%s", subnets[i].name);
        
        printf("Enter the subnet size (1-32): ");
        scanf("%d", &subnets[i].size);
        
        if(subnets[i].size > 32 || subnets[i].size < 1) {
            printf("Invalid subnet size.\n");
            exit(1);
        }
        
        subnets[i].mask = (int)pow(2, subnets[i].size) - 1;
    }
    
    int ip;
    printf("Enter the IP address: ");
    scanf("%d", &ip);
    
    for(i = 0; i < num_subnets; i++) {
        int subnet_num = calculate_subnet(ip, subnets[i].size);
        printf("The IP address %d belongs to subnet %s with subnet number %d.\n", ip, subnets[i].name, subnet_num);
    }
    
    return 0;
}