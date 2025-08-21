//MISTRAL-7B DATASET v1.0 Category: Cafe Billing System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define TABLE_SIZE 101

typedef struct {
    char name[20];
    int price;
} Item;

typedef struct HashNode {
    Item item;
    struct HashNode *next;
} HashNode;

HashNode *table[TABLE_SIZE];

void init_hash_table() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++)
        table[i] = NULL;
}

int hash_func(const char *str) {
    int h = 0, i;
    for (i = 0; str[i]; i++)
        h = (h * 31 + str[i]) % TABLE_SIZE;
    return h;
}

void add_item(const char *name, int price) {
    int h = hash_func(name);
    HashNode *new_node = (HashNode *) malloc(sizeof(HashNode));
    strcpy(new_node->item.name, name);
    new_node->item.price = price;
    new_node->next = table[h];
    table[h] = new_node;
}

void remove_item(const char *name) {
    int h = hash_func(name);
    HashNode *prev = NULL, *curr = table[h];
    while (curr) {
        if (strcmp(curr->item.name, name) == 0) {
            if (prev)
                prev->next = curr->next;
            else
                table[h] = curr->next;
            free(curr);
            return;
        }
        prev = curr;
        curr = curr->next;
    }
}

void print_menu() {
    int i;
    for (i = 0; i < TABLE_SIZE; i++) {
        if (!table[i])
            continue;
        printf("%d. %s - %d\n", i, table[i]->item.name, table[i]->item.price);
    }
}

int main() {
    init_hash_table();

    add_item("Cappuccino", 3);
    add_item("Latte", 4);
    add_item("Espresso", 2);

    print_menu();

    int choice, qty, total = 0;
    char name[20];

    while (1) {
        printf("\nEnter the number of the item you want to order, or 0 to quit: ");
        scanf("%d", &choice);

        if (choice == 0)
            break;

        if (choice < 0 || choice >= TABLE_SIZE) {
            printf("Invalid choice! Try again.\n");
            continue;
        }

        printf("Enter the quantity: ");
        scanf("%d", &qty);

        total += table[choice]->item.price * qty;

        printf("Adding %d %s(s) to your order.\n", qty, table[choice]->item.name);

        remove_item(table[choice]->item.name);
    }

    printf("Your total is %d.\n", total);

    return 0;
}