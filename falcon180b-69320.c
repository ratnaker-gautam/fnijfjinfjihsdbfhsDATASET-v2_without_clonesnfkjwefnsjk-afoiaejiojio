//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 32

typedef struct {
    char *name;
    int size;
    int mask;
} Subnet;

Subnet *subnets = NULL;
int num_subnets = 0;

void add_subnet(char *name, int size, int mask) {
    Subnet *new_subnet = malloc(sizeof(Subnet));
    if (new_subnet == NULL) {
        printf("Error: Out of memory\n");
        exit(1);
    }
    strcpy(new_subnet->name, name);
    new_subnet->size = size;
    new_subnet->mask = mask;
    subnets = realloc(subnets, sizeof(Subnet) * ++num_subnets);
    subnets[num_subnets - 1] = *new_subnet;
}

void print_subnets() {
    printf("Subnets:\n");
    for (int i = 0; i < num_subnets; i++) {
        printf("%s (%d hosts)\n", subnets[i].name, (int)pow(2, subnets[i].size) - 2);
    }
}

int main() {
    char input[MAX_SUBNET_SIZE];
    int size, mask;
    while (fgets(input, MAX_SUBNET_SIZE, stdin)!= NULL) {
        if (strlen(input) == 0) {
            break;
        }
        if (input[0] == '#') {
            continue;
        }
        if (sscanf(input, "%s %d %d", input, &size, &mask)!= 3) {
            printf("Error: Invalid input format\n");
            continue;
        }
        if (size < 1 || size > 32 || mask < 0 || mask > 32) {
            printf("Error: Invalid subnet size or mask\n");
            continue;
        }
        add_subnet(input, size, mask);
    }
    print_subnets();
    return 0;
}