//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int quantity;
    float price;
} item;

int main() {
    srand(time(NULL));
    int num_items = 100;
    item items[num_items];
    char buffer[50];
    int menu_option;
    char* choices[] = {"Add item", "Remove item", "Search item", "List items", "Exit"};
    int num_choices = 5;

    // Generate random items
    for (int i = 0; i < num_items; i++) {
        snprintf(buffer, sizeof(buffer), "Item %d", i);
        strcpy(items[i].name, buffer);
        items[i].quantity = rand() % 100;
        items[i].price = (float)rand() / RAND_MAX * 100;
    }

    // Main loop
    while (1) {
        // Display menu
        printf("Welcome to the Medical Store Management System 2042!\n");
        for (int i = 0; i < num_choices; i++) {
            printf("%d. %s\n", i + 1, choices[i]);
        }

        // Get menu option
        printf("Enter your choice: ");
        scanf("%d", &menu_option);

        // Process menu option
        switch (menu_option) {
            case 1:
                // Add item
                printf("Enter item name: ");
                scanf("%s", buffer);
                strcpy(items[num_items].name, buffer);
                printf("Enter item quantity: ");
                scanf("%d", &items[num_items].quantity);
                printf("Enter item price: ");
                scanf("%f", &items[num_items].price);
                num_items++;
                break;
            case 2:
                // Remove item
                printf("Enter item name: ");
                scanf("%s", buffer);
                int item_index = -1;
                for (int i = 0; i < num_items; i++) {
                    if (strcmp(items[i].name, buffer) == 0) {
                        item_index = i;
                        break;
                    }
                }
                if (item_index == -1) {
                    printf("Item not found!\n");
                } else {
                    for (int i = item_index; i < num_items - 1; i++) {
                        items[i] = items[i + 1];
                    }
                    num_items--;
                }
                break;
            case 3:
                // Search item
                printf("Enter item name: ");
                scanf("%s", buffer);
                item_index = -1;
                for (int i = 0; i < num_items; i++) {
                    if (strcmp(items[i].name, buffer) == 0) {
                        item_index = i;
                        break;
                    }
                }
                if (item_index == -1) {
                    printf("Item not found!\n");
                } else {
                    printf("Item found!\n");
                    printf("Name: %s\n", items[item_index].name);
                    printf("Quantity: %d\n", items[item_index].quantity);
                    printf("Price: %f\n", items[item_index].price);
                }
                break;
            case 4:
                // List items
                for (int i = 0; i < num_items; i++) {
                    printf("Item %d\n", i + 1);
                    printf("Name: %s\n", items[i].name);
                    printf("Quantity: %d\n", items[i].quantity);
                    printf("Price: %f\n", items[i].price);
                    printf("\n");
                }
                break;
            case 5:
                // Exit
                printf("Thank you for using the Medical Store Management System 2042!\n");
                return 0;
            default:
                printf("Invalid choice!\n");
                break;
        }
    }

    return 0;
}