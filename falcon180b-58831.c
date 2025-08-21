//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    double cost;
} item_t;

item_t items[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, double cost) {
    strncpy(items[num_items].name, name, MAX_NAME_LEN);
    items[num_items].cost = cost;
    num_items++;
}

double get_total_cost(void) {
    double total_cost = 0.0;
    for (int i = 0; i < num_items; i++) {
        total_cost += items[i].cost;
    }
    return total_cost;
}

void print_items(void) {
    printf("Item\t\tCost\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s\t%.2f\n", items[i].name, items[i].cost);
    }
}

int main(void) {
    char input[256];
    while (fgets(input, sizeof(input), stdin)!= NULL) {
        char *token = strtok(input, "\t\n");
        while (token!= NULL) {
            if (strcmp(token, "add") == 0) {
                token = strtok(NULL, "\t\n");
                add_item(token, 0.0);
            } else if (strcmp(token, "remove") == 0) {
                token = strtok(NULL, "\t\n");
                for (int i = 0; i < num_items; i++) {
                    if (strcmp(items[i].name, token) == 0) {
                        num_items--;
                        for (int j = i; j < num_items; j++) {
                            items[j] = items[j+1];
                        }
                        break;
                    }
                }
            } else if (strcmp(token, "total") == 0) {
                printf("Total Cost: %.2f\n", get_total_cost());
            } else if (strcmp(token, "list") == 0) {
                print_items();
            }
            token = strtok(NULL, "\t\n");
        }
    }
    return 0;
}