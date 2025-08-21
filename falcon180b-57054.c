//Falcon-180B DATASET v1.0 Category: Subnet Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SUBNETS 100
#define MAX_SUBNET_SIZE 1000

typedef struct {
    int subnet_id;
    char *name;
    int size;
} Subnet;

Subnet subnets[MAX_SUBNETS];
int num_subnets = 0;

void add_subnet(int subnet_id, char *name, int size) {
    if (num_subnets >= MAX_SUBNETS) {
        printf("Error: Too many subnets!\n");
        exit(1);
    }
    subnets[num_subnets] = (Subnet) {
       .subnet_id = subnet_id,
       .name = strdup(name),
       .size = size
    };
    num_subnets++;
}

int main() {
    add_subnet(1, "Wasteland", 100);
    add_subnet(2, "Ruins", 50);
    add_subnet(3, "Scrapyard", 25);

    int choice;
    while (1) {
        printf("Choose an option:\n");
        printf("1. Add a subnet\n");
        printf("2. Remove a subnet\n");
        printf("3. List subnets\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1: {
            int subnet_id;
            char name[MAX_SUBNET_SIZE];
            int size;
            printf("Enter subnet ID: ");
            scanf("%d", &subnet_id);
            printf("Enter subnet name: ");
            scanf("%s", name);
            printf("Enter subnet size: ");
            scanf("%d", &size);
            add_subnet(subnet_id, name, size);
            break;
        }
        case 2: {
            int subnet_id;
            printf("Enter subnet ID to remove: ");
            scanf("%d", &subnet_id);
            for (int i = 0; i < num_subnets; i++) {
                if (subnets[i].subnet_id == subnet_id) {
                    free(subnets[i].name);
                    for (int j = i; j < num_subnets - 1; j++) {
                        subnets[j] = subnets[j + 1];
                    }
                    num_subnets--;
                    break;
                }
            }
            break;
        }
        case 3: {
            printf("Subnets:\n");
            for (int i = 0; i < num_subnets; i++) {
                printf("%d. %s (%d)\n", i + 1, subnets[i].name, subnets[i].size);
            }
            break;
        }
        case 4:
            exit(0);
        default:
            printf("Invalid option.\n");
        }
    }

    return 0;
}