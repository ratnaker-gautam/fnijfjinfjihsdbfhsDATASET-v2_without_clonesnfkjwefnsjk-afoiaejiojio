//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 10
#define MAX_SUBNET_SIZE 32
#define MAX_SUBNET_NAME_LEN 64

typedef struct {
    char name[MAX_SUBNET_NAME_LEN];
    int size;
} subnet_t;

int num_subnets = 0;
subnet_t subnets[MAX_SUBNETS];

void add_subnet(char *name, int size) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Maximum number of subnets reached.\n");
        return;
    }

    strncpy(subnets[num_subnets].name, name, MAX_SUBNET_NAME_LEN);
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
    char input[1024];
    char *token;

    while (fgets(input, sizeof(input), stdin)!= NULL) {
        token = strtok(input, " \t\r\n");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            token = strtok(NULL, " \t\r\n");
            if (token == NULL) {
                printf("Error: Subnet name required for add command.\n");
                continue;
            }

            int size;
            if (sscanf(token, "%d", &size)!= 1 || size <= 0 || size > MAX_SUBNET_SIZE) {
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