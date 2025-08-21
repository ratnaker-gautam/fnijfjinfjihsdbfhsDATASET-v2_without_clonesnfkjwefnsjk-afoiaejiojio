//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 100
#define MAX_OCTETS 4

typedef struct {
    char subnet[MAX_OCTETS];
    int prefix;
} Subnet;

void print_subnets(Subnet *subnets, int num_subnets) {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s/%d\n", subnets[i].subnet, subnets[i].prefix);
    }
}

int main() {
    char ip_address[MAX_OCTETS] = {0};
    int num_octets = 0;
    printf("Enter an IP address: ");
    fgets(ip_address, MAX_OCTETS, stdin);
    while (isspace(ip_address[num_octets])) {
        num_octets++;
    }
    if (num_octets!= 4) {
        printf("Invalid IP address.\n");
        return 1;
    }
    int prefix = 0;
    printf("Enter the prefix length: ");
    scanf("%d", &prefix);
    if (prefix < 0 || prefix > 32) {
        printf("Invalid prefix length.\n");
        return 1;
    }
    Subnet *subnets = malloc(MAX_SUBNETS * sizeof(Subnet));
    int num_subnets = 0;
    int num_bits = 32 - prefix;
    int subnet_index = 0;
    for (int i = 0; i < num_octets; i++) {
        char octet[MAX_OCTETS] = {0};
        strncat(octet, ip_address + i, 1);
        int octet_int = atoi(octet);
        int subnet_int = (octet_int >> (8 - num_bits)) << (8 - num_bits);
        strncpy(subnets[subnet_index].subnet, ip_address + i, 1);
        subnets[subnet_index].prefix = prefix;
        subnet_index++;
        if (subnet_index >= MAX_SUBNETS) {
            printf("Too many subnets.\n");
            return 1;
        }
    }
    print_subnets(subnets, num_subnets);
    free(subnets);
    return 0;
}