//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 256
#define MAX_SUBNET_SIZE 32

typedef struct {
    char name[MAX_SUBNETS][MAX_SUBNET_SIZE];
    int num_subnets;
} SubnetCalculator;

void init_subnet_calculator(SubnetCalculator* sc) {
    sc->num_subnets = 0;
    for (int i = 0; i < MAX_SUBNETS; i++) {
        strcpy(sc->name[i], "");
    }
}

void add_subnet(SubnetCalculator* sc, char* subnet_name) {
    if (sc->num_subnets >= MAX_SUBNETS) {
        printf("Error: Too many subnets!\n");
        return;
    }

    strncpy(sc->name[sc->num_subnets], subnet_name, MAX_SUBNET_SIZE);
    sc->num_subnets++;
}

void print_subnets(SubnetCalculator* sc) {
    for (int i = 0; i < sc->num_subnets; i++) {
        printf("%s\n", sc->name[i]);
    }
}

int main() {
    SubnetCalculator sc;
    init_subnet_calculator(&sc);

    char input[MAX_SUBNET_SIZE];
    while (fgets(input, MAX_SUBNET_SIZE, stdin)) {
        if (input[0] == '\n') {
            print_subnets(&sc);
        } else {
            char* subnet_name = strtok(input, " ");
            add_subnet(&sc, subnet_name);
        }
    }

    return 0;
}