//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    char mask[MAX_SUBNET_SIZE];
    char wildcard[MAX_SUBNET_SIZE];
    char broadcast[MAX_SUBNET_SIZE];
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char* name, char* mask) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }
    strcpy(subnets[num_subnets].name, name);
    strcpy(subnets[num_subnets].mask, mask);
    num_subnets++;
}

void calculate_wildcard(char* mask, char* wildcard) {
    int i = 0, j = 0;
    while (mask[i]!= '\0') {
        if (mask[i] == '.' || mask[i] == ':') {
            wildcard[j] = '*';
            j++;
        } else {
            wildcard[j] = mask[i];
            j++;
        }
        i++;
    }
    wildcard[j] = '\0';
}

void calculate_broadcast(char* name, char* mask, char* broadcast) {
    int i = 0, j = 0;
    while (name[i]!= '\0') {
        if (name[i] == '.') {
            broadcast[j] = '.';
            j++;
        } else if (name[i] == ':') {
            broadcast[j] = ':';
            j++;
        } else {
            int k = 0;
            while (mask[k] == '*') {
                k++;
            }
            if (name[i] == mask[k]) {
                broadcast[j] = name[i];
            } else {
                broadcast[j] = mask[k];
            }
            j++;
        }
        i++;
    }
    broadcast[j] = '\0';
}

void print_subnets() {
    printf("Subnet\tMask\tWildcard\tBroadcast\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s\t%s\t%s\t%s\n", subnets[i].name, subnets[i].mask, subnets[i].wildcard, subnets[i].broadcast);
    }
}

int main() {
    add_subnet("192.168.1.0", "255.255.255.0");
    add_subnet("10.0.0.0", "255.0.0.0");
    print_subnets();
    return 0;
}