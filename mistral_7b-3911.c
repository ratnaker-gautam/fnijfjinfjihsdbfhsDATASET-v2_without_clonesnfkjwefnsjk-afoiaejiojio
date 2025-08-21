//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define WIDTH 40
#define HEIGHT 25

typedef struct {
    char name[MAX_NAME_LEN];
    int stock;
} Item;

typedef struct {
    int x, y;
} Position;

Item items[MAX_ITEMS];
Position current_position = {0, 0};

void print_banner() {
    printf("%.*s%s%.*s\n", (int)(WIDTH/2 - 11 - strlen("Warehouse Management System")/2), "", "Warehouse Management System", (int)(WIDTH/2 - 11 - strlen("-------------------------")/2), "");
    printf("-------------------------");
}

void list_items() {
    int i;

    print_banner();

    printf("| %-15s | %-5s |\n", "Item Name", "Stock");
    printf("-------------------------");

    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].stock > 0) {
            printf("| %-15s | %-5d |\n", items[i].name, items[i].stock);
        }
    }

    printf("\n");
}

void add_item(char *name) {
    int i;

    if (current_position.x >= WIDTH || current_position.y >= HEIGHT) {
        printf("Warehouse is full!\n");
        return;
    }

    for (i = 0; i < MAX_ITEMS && items[i].stock > 0; i++);

    if (i >= MAX_ITEMS) {
        printf("No space for new item!\n");
        return;
    }

    strcpy(items[i].name, name);
    items[i].stock = 10;

    current_position.x += 15 + strlen(name);
}

int main() {
    char input[MAX_NAME_LEN];
    int choice;

    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(items[i].name, "");
        items[i].stock = 0;
    }

    while (1) {
        system("clear");
        list_items();
        printf("1. Add new item\n2. Quit\nEnter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("Enter item name: ");
            scanf("%s", input);
            add_item(input);
        } else {
            break;
        }
    }

    return 0;
}