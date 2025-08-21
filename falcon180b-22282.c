//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 1000
#define MAX_SUBNET_SIZE 32

typedef struct {
    char name[MAX_SUBNET_SIZE];
    int size;
} Subnet;

Subnet subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(char* name, int size) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[num_subnets].name, name, MAX_SUBNET_SIZE);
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
    while (fgets(input, MAX_SUBNET_SIZE, stdin)!= NULL) {
        char* token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Invalid subnet name.\n");
                continue;
            }

            char* size_str = strtok(NULL, " ");
            if (size_str == NULL) {
                printf("Error: Invalid subnet size.\n");
                continue;
            }

            int size = atoi(size_str);
            if (size <= 0 || size > 32) {
                printf("Error: Invalid subnet size.\n");
                continue;
            }

            add_subnet(token, size);
        } else if (strcmp(token, "print") == 0) {
            print_subnets();
        } else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}