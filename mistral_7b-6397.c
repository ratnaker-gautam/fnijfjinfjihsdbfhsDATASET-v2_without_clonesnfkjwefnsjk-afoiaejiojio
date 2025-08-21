//MISTRAL-7B DATASET v1.0 Category: Subnet Calculator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_IPS 100
#define MAX_SUBNETS 20
#define MAX_MASK_LEN 32
#define MAX_NET_NAME_LEN 50

typedef struct {
    unsigned int ip[4];
    unsigned int netmask[4];
    unsigned int broadcast[4];
    char net_name[MAX_NET_NAME_LEN];
} subnet_t;

void bin2dec(unsigned char *bin, unsigned int *dec, int len) {
    unsigned int num = 0;
    for (int i = 0; i < len; i++) {
        num <<= 1;
        num += bin[i];
    }
    *dec = num;
}

void print_subnet(subnet_t *subnet) {
    printf("%s:\n", subnet->net_name);
    printf("IP Address: ");
    for (int i = 0; i < 4; i++)
        printf("%d.", subnet->ip[i]);
    printf("\nNetmask: ");
    for (int i = 0; i < 4; i++)
        printf("%d.", subnet->netmask[i]);
    printf("\nBroadcast: ");
    for (int i = 0; i < 4; i++)
        printf("%d.", subnet->broadcast[i]);
    printf("\n");
}

void calculate_subnet(subnet_t *subnet, unsigned int ip[4], unsigned int subnet_mask[4]) {
    unsigned int netmask_dec[4], ip_dec[4], broadcast_dec[4];

    bin2dec(subnet_mask, netmask_dec, 4);
    bin2dec(ip, ip_dec, 4);

    for (int i = 0; i < 4; i++) {
        subnet->ip[i] = ip[i];
        subnet->netmask[i] = netmask_dec[i];

        broadcast_dec[i] = ip_dec[i] | ~netmask_dec[i];
        subnet->broadcast[i] = broadcast_dec[i];
    }

    sprintf(subnet->net_name, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);
}

int main() {
    subnet_t subnets[MAX_SUBNETS];
    unsigned int ip[4], subnet_mask[4];

    printf("Subnet Calculator v1.0\n");
    printf("----------------------\n");

    for (int i = 0; i < MAX_SUBNETS; i++) {
        printf("Enter IP address and Subnet mask (e.g. 192.168.1.0 255.255.255.0): ");
        scanf("%d.%d.%d.%d%*s%d.%d.%d.%d", &ip[0], &ip[1], &ip[2], &ip[3], &subnet_mask[0], &subnet_mask[1], &subnet_mask[2], &subnet_mask[3]);

        calculate_subnet(&subnets[i], ip, subnet_mask);
        print_subnet(&subnets[i]);
    }

    return 0;
}