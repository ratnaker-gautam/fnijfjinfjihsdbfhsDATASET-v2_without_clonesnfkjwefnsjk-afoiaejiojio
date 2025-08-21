//Gemma-7B DATASET v1.0 Category: Subnet Calculator ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_SUBNET_CALCULATOR_SIZE 1024

typedef struct subnet_calculator {
    int subnet_mask_length;
    int host_mask_length;
    int num_hosts;
    int num_networks;
    char subnet_mask[MAX_SUBNET_CALCULATOR_SIZE];
    char host_mask[MAX_SUBNET_CALCULATOR_SIZE];
    char network_address[MAX_SUBNET_CALCULATOR_SIZE];
} subnet_calculator;

subnet_calculator *subnet_calculator_create() {
    subnet_calculator *sc = (subnet_calculator *)malloc(sizeof(subnet_calculator));
    sc->subnet_mask_length = 0;
    sc->host_mask_length = 0;
    sc->num_hosts = 0;
    sc->num_networks = 0;
    sc->subnet_mask[0] = 0;
    sc->host_mask[0] = 0;
    sc->network_address[0] = 0;
    return sc;
}

void subnet_calculator_calculate(subnet_calculator *sc, char *subnet_mask, int subnet_mask_length) {
    sc->subnet_mask_length = subnet_mask_length;
    sc->host_mask_length = 32 - subnet_mask_length;
    sc->num_hosts = pow(2, sc->host_mask_length) - 2;
    sc->num_networks = pow(2, sc->subnet_mask_length) - 2;
    memcpy(sc->subnet_mask, subnet_mask, sc->subnet_mask_length);
    memcpy(sc->host_mask, subnet_mask, sc->host_mask_length);
    sprintf(sc->network_address, "192.168.%d.0", sc->num_networks);
}

void subnet_calculator_destroy(subnet_calculator *sc) {
    free(sc);
}

int main() {
    subnet_calculator *sc = subnet_calculator_create();
    subnet_calculator_calculate(sc, "255.255.255.0", 24);
    printf("Subnet Mask: %s\n", sc->subnet_mask);
    printf("Host Mask: %s\n", sc->host_mask);
    printf("Number of Hosts: %d\n", sc->num_hosts);
    printf("Number of Networks: %d\n", sc->num_networks);
    printf("Network Address: %s\n", sc->network_address);
    subnet_calculator_destroy(sc);
    return 0;
}