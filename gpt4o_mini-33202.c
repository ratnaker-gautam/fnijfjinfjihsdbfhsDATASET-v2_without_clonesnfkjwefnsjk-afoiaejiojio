//GPT-4o-mini DATASET v1.0 Category: File handling ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define FILENAME "scavenged_items.txt"

typedef struct {
    char name[50];
    int quantity;
} Item;

void display_items(Item items[], int count) {
    printf("\nAvailable Items in the Wasteland:\n");
    printf("------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - Quantity: %d\n", i + 1, items[i].name, items[i].quantity);
    }
    printf("------------------------------\n");
}

void add_item(Item items[], int *count) {
    if (*count >= MAX_ITEMS) {
        printf("Cannot add more items. Inventory is full.\n");
        return;
    }

    char item_name[50];
    int item_quantity;

    printf("Enter the name of the item: ");
    scanf(" %[^\n]", item_name);
    printf("Enter the quantity of the item: ");
    scanf("%d", &item_quantity);

    strcpy(items[*count].name, item_name);
    items[*count].quantity = item_quantity;
    (*count)++;

    printf("Item added successfully!\n");
}

void save_to_file(Item items[], int count) {
    FILE *file = fopen(FILENAME, "w");
    if (!file) {
        perror("Unable to save to file");
        return;
    }

    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%d\n", items[i].name, items[i].quantity);
    }

    fclose(file);
    printf("Inventory saved to %s\n", FILENAME);
}

void load_from_file(Item items[], int *count) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        perror("No previous inventory found, starting fresh!");
        return;
    }

    while (fscanf(file, " %49[^,],%d\n", items[*count].name, &items[*count].quantity) != EOF) {
        (*count)++;
        if (*count >= MAX_ITEMS) {
            break;
        }
    }

    fclose(file);
    printf("Inventory loaded successfully!\n");
}

void delete_item(Item items[], int *count) {
    int index;

    if (*count == 0) {
        printf("No items to delete.\n");
        return;
    }

    display_items(items, *count);
    printf("Enter the number of the item to delete: ");
    scanf("%d", &index);
    index--; // Convert to zero-based index

    if (index < 0 || index >= *count) {
        printf("Invalid index.\n");
        return;
    }

    for (int i = index; i < *count - 1; i++) {
        items[i] = items[i + 1];
    }
    (*count)--;

    printf("Item deleted successfully!\n");
}

int main() {
    Item items[MAX_ITEMS];
    int count = 0;
    int choice;

    load_from_file(items, &count);

    do {
        printf("\n--- Wasteland Inventory System ---\n");
        printf("1. Add Item\n");
        printf("2. Delete Item\n");
        printf("3. Display Items\n");
        printf("4. Save Inventory\n");
        printf("5. Load Inventory\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_item(items, &count);
                break;
            case 2:
                delete_item(items, &count);
                break;
            case 3:
                display_items(items, count);
                break;
            case 4:
                save_to_file(items, count);
                break;
            case 5:
                load_from_file(items, &count);
                break;
            case 6:
                printf("Wasteland Inventory System shutting down...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 6);

    return 0;
}