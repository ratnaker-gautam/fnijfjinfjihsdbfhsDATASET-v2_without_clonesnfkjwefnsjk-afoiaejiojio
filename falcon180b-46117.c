//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32

typedef struct {
    char *name;
    int size;
} Subnet;

int num_subnets = 0;
Subnet subnets[MAX_SUBNETS];

void add_subnet(char *name, int size) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }
    subnets[num_subnets].name = strdup(name);
    subnets[num_subnets].size = size;
    num_subnets++;
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s (%d)\n", subnets[i].name, subnets[i].size);
    }
}

int main() {
    char input[MAX_SUBNET_SIZE];
    char *token;
    int size;

    printf("Enter subnet names and sizes (one per line):\n");
    while (fgets(input, MAX_SUBNET_SIZE, stdin)!= NULL) {
        token = strtok(input, " ");
        if (token == NULL) {
            printf("Error: Invalid input.\n");
            continue;
        }
        size = atoi(token);
        if (size <= 0 || size > MAX_SUBNET_SIZE) {
            printf("Error: Invalid subnet size.\n");
            continue;
        }
        add_subnet(token, size);
    }

    print_subnets();

    return 0;
}