//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_MASK_SIZE 8
#define MAX_SUBNET_BITS 32

typedef struct {
    char name[64];
    char ip[16];
    char mask[16];
    int bits;
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

int add_subnet(char* name, char* ip, char* mask, int bits) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return -1;
    }

    strncpy(subnets[num_subnets].name, name, 64);
    strncpy(subnets[num_subnets].ip, ip, 16);
    strncpy(subnets[num_subnets].mask, mask, 16);
    subnets[num_subnets].bits = bits;

    num_subnets++;

    return 0;
}

int main() {
    char input[1024];
    char* name = NULL;
    char* ip = NULL;
    char* mask = NULL;
    int bits = 0;

    printf("Welcome to the Subnet Calculator!\n");

    while (fgets(input, 1024, stdin)) {
        if (input[0] == '#') {
            continue;
        }

        if (name == NULL && strncmp(input, "Subnet Name:", 11) == 0) {
            name = input + 11;
        } else if (ip == NULL && strncmp(input, "IP Address:", 11) == 0) {
            ip = input + 11;
        } else if (mask == NULL && strncmp(input, "Subnet Mask:", 12) == 0) {
            mask = input + 12;
        } else if (bits == 0 && strncmp(input, "Subnet Bits:", 11) == 0) {
            bits = atoi(input + 11);
        } else if (name!= NULL && ip!= NULL && mask!= NULL && bits!= 0) {
            add_subnet(name, ip, mask, bits);

            name = NULL;
            ip = NULL;
            mask = NULL;
            bits = 0;
        }
    }

    if (name!= NULL || ip!= NULL || mask!= NULL || bits!= 0) {
        printf("Error: Invalid input.\n");
    } else {
        printf("Subnet calculation complete.\n");
    }

    return 0;
}