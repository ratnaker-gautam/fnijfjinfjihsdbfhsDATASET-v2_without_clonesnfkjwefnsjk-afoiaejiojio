//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_NAME_LENGTH 64

typedef struct {
    char name[MAX_SUBNET_NAME_LENGTH];
    int subnet_size;
    int subnet_count;
} subnet_t;

subnet_t subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char* name, int size) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }
    subnet_t* new_subnet = &subnets[num_subnets];
    strncpy(new_subnet->name, name, MAX_SUBNET_NAME_LENGTH);
    new_subnet->subnet_size = size;
    new_subnet->subnet_count = 0;
    num_subnets++;
}

void remove_subnet(int index) {
    if (index < 0 || index >= num_subnets) {
        printf("Error: Invalid subnet index.\n");
        return;
    }
    num_subnets--;
    for (int i = index; i < num_subnets; i++) {
        subnets[i] = subnets[i+1];
    }
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s (%d hosts)\n", subnets[i].name, 1 << (32 - subnets[i].subnet_size));
    }
}

int main() {
    char input[MAX_SUBNET_NAME_LENGTH + 1];
    while (1) {
        printf("Enter subnet name (leave blank to exit): ");
        fgets(input, MAX_SUBNET_NAME_LENGTH, stdin);
        input[strcspn(input, "\n")] = '\0';
        if (strlen(input) == 0) {
            break;
        }
        add_subnet(input, 32);
    }
    print_subnets();
    return 0;
}