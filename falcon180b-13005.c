//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNET_SIZE 32
#define MAX_SUBNETS 100

typedef struct {
    int subnet_size;
    char subnet_mask[MAX_SUBNET_SIZE];
    int num_subnets;
    char subnet_list[MAX_SUBNETS][MAX_SUBNET_SIZE];
} SubnetCalculator;

void initialize_subnet_calculator(SubnetCalculator* sc) {
    sc->subnet_size = 0;
    strcpy(sc->subnet_mask, "0.0.0.0");
    sc->num_subnets = 0;
}

void add_subnet(SubnetCalculator* sc, char* subnet_mask) {
    int i = 0;
    int j = 0;
    int k = 0;
    int count = 0;

    while (subnet_mask[i]!= '\0') {
        if (subnet_mask[i] == '.') {
            count++;
        }
        i++;
    }

    if (count > sc->subnet_size) {
        sc->subnet_size = count;
        strcpy(sc->subnet_mask, subnet_mask);
    }

    while (count >= 0) {
        if (subnet_mask[i] == '.') {
            j = i + 1;
            while (subnet_mask[j]!= '.') {
                sc->subnet_list[k][j - i - 1] = subnet_mask[j];
                j++;
            }
            k++;
            i = j;
        } else {
            i++;
        }
        count--;
    }

    sc->num_subnets++;
}

void print_subnets(SubnetCalculator* sc) {
    int i = 0;
    int j = 0;

    printf("Subnet Mask: %s\n", sc->subnet_mask);
    printf("Number of Subnets: %d\n", sc->num_subnets);

    for (i = 0; i < sc->num_subnets; i++) {
        printf("Subnet %d: ", i + 1);
        for (j = 0; j < sc->subnet_size; j++) {
            printf("%c", sc->subnet_list[i][j]);
        }
        printf("\n");
    }
}

int main() {
    SubnetCalculator sc;
    initialize_subnet_calculator(&sc);

    add_subnet(&sc, "192.168.0.0");
    add_subnet(&sc, "192.168.1.0");
    add_subnet(&sc, "192.168.2.0");

    print_subnets(&sc);

    return 0;
}