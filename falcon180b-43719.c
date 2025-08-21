//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 1000

typedef struct {
    char name[20];
    int num_subnets;
    int *subnets;
} SubnetCalculator;

void init_subnet_calculator(SubnetCalculator *sc) {
    sc->num_subnets = 0;
    sc->subnets = NULL;
}

void add_subnet(SubnetCalculator *sc, int subnet) {
    if (sc->num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    sc->subnets = realloc(sc->subnets, sizeof(int) * (sc->num_subnets + 1));
    sc->subnets[sc->num_subnets] = subnet;
    sc->num_subnets++;
}

int main() {
    SubnetCalculator sc;
    init_subnet_calculator(&sc);

    char input[100];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, " ");
        if (token == NULL)
            continue;

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Subnet address not provided.\n");
                continue;
            }

            int subnet = atoi(token);
            add_subnet(&sc, subnet);
        } else if (strcmp(token, "remove") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Subnet address not provided.\n");
                continue;
            }

            int subnet = atoi(token);
            int i;
            for (i = 0; i < sc.num_subnets; i++) {
                if (sc.subnets[i] == subnet) {
                    sc.subnets[i] = sc.subnets[sc.num_subnets - 1];
                    sc.num_subnets--;
                    break;
                }
            }
        } else if (strcmp(token, "list") == 0) {
            printf("Current subnets:\n");
            for (int i = 0; i < sc.num_subnets; i++) {
                printf("%d\n", sc.subnets[i]);
            }
        } else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}