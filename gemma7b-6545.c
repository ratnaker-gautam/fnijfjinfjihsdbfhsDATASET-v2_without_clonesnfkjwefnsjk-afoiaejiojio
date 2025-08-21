//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[20];
    int quantity;
    struct Item* next;
} Item;

Item* insertItem(Item* head) {
    Item* newNode = malloc(sizeof(Item));
    scanf("Enter item name: ", newNode->name);
    scanf("Enter quantity: ", &newNode->quantity);

    if (head == NULL) {
        head = newNode;
    } else {
        newNode->next = head;
        head = newNode;
    }

    return head;
}

void displayItems(Item* head) {
    while (head) {
        printf("%s - %d\n", head->name, head->quantity);
        head = head->next;
    }
}

void updateQuantity(Item* head, char* itemName) {
    Item* currentItem = head;

    while (currentItem) {
        if (strcmp(currentItem->name, itemName) == 0) {
            printf("Enter new quantity: ");
            scanf("%d", &currentItem->quantity);
            return;
        }

        currentItem = currentItem->next;
    }

    printf("Item not found.\n");
}

int main() {
    Item* head = NULL;

    while (1) {
        printf("Choose an action:\n");
        printf("1. Insert item\n");
        printf("2. Display items\n");
        printf("3. Update quantity\n");
        printf("4. Exit\n");

        int choice = scanf("Enter your choice: ");

        switch (choice) {
            case 1:
                head = insertItem(head);
                break;
            case 2:
                displayItems(head);
                break;
            case 3:
                updateQuantity(head, "Item Name");
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}