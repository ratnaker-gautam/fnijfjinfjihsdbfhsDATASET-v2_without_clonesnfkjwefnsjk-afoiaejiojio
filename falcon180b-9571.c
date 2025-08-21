//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 100

typedef struct {
    char *ip;
    int mask;
} subnet;

subnet subnets[MAX_SUBNETS];
int num_subnets;

void add_subnet(char *ip, int mask) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached\n");
        return;
    }

    subnets[num_subnets].ip = strdup(ip);
    subnets[num_subnets].mask = mask;
    num_subnets++;
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s/%d\n", subnets[i].ip, subnets[i].mask);
    }
}

int main() {
    char input[100];
    char *ip, *mask_str;
    int mask;

    num_subnets = 0;

    printf("Enter subnets in the format IP/mask:\n");
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        ip = strtok(input, "/");
        mask_str = strtok(NULL, "/");

        if (ip == NULL || mask_str == NULL) {
            printf("Invalid input\n");
            continue;
        }

        mask = atoi(mask_str);
        if (mask < 1 || mask > 32) {
            printf("Invalid mask\n");
            continue;
        }

        add_subnet(ip, mask);
    }

    print_subnets();

    return 0;
}