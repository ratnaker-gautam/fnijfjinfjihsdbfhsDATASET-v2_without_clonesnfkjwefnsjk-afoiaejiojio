//GPT-4o-mini DATASET v1.0 Category: Medical Store Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100
#define NAME_LEN 50

struct Medicine {
    char name[NAME_LEN];
    int quantity;
    float price;
};

struct Store {
    struct Medicine medicines[MAX_MEDICINES];
    int count;
};

void initializeStore(struct Store *store) {
    store->count = 0;
}

void addMedicine(struct Store *store) {
    if (store->count >= MAX_MEDICINES) {
        printf("Alas! The shelves are full, no more potions can be added.\n");
        return;
    }
    struct Medicine newMedicine;

    printf("Pray, enter the name of the potion: ");
    scanf(" %49[^\n]", newMedicine.name);
    
    printf("How many vials dost thou possess? ");
    scanf("%d", &newMedicine.quantity);
    
    printf("What is the value of this potion in golden crowns? ");
    scanf("%f", &newMedicine.price);
    
    store->medicines[store->count++] = newMedicine;
    printf("Huzzah! The potion '%s' hath been added to the inventory!\n", newMedicine.name);
}

void displayMedicines(struct Store *store) {
    if (store->count == 0) {
        printf("The shelves are bare! No potions to show.\n");
        return;
    }
    printf("=== Inventory of Potions ===\n");
    for (int i = 0; i < store->count; i++) {
        printf("Potion Name: %s, Quantity: %d, Price: %.2f\n",
               store->medicines[i].name,
               store->medicines[i].quantity,
               store->medicines[i].price);
    }
    printf("============================\n");
}

void sellMedicine(struct Store *store) {
    char name[NAME_LEN];
    int quantity;

    printf("Which potion dost thou wish to purchase? ");
    scanf(" %49[^\n]", name);
    
    printf("How many vials dost thou desire? ");
    scanf("%d", &quantity);
    
    for (int i = 0; i < store->count; i++) {
        if (strcmp(store->medicines[i].name, name) == 0) {
            if (store->medicines[i].quantity < quantity) {
                printf("Alas! Not enough potions. Only %d vials available.\n", store->medicines[i].quantity);
                return;
            }
            store->medicines[i].quantity -= quantity;
            printf("Thou hath purchased %d vials of '%s' for %.2f golden crowns.\n", quantity,
                   store->medicines[i].name,
                   store->medicines[i].price * quantity);
            return;
        }
    }
    printf("The potion '%s' is not found in our apothecary.\n", name);
}

void saveStoreData(struct Store *store) {
    FILE *file = fopen("medicines_data.txt", "w");
    if (!file) {
        printf("Could not save the data. The file could not be created!\n");
        return;
    }
    for (int i = 0; i < store->count; i++) {
        fprintf(file, "%s,%d,%.2f\n", store->medicines[i].name, store->medicines[i].quantity, store->medicines[i].price);
    }
    fclose(file);
    printf("The inventory hath been saved for posterity!\n");
}

void loadStoreData(struct Store *store) {
    FILE *file = fopen("medicines_data.txt", "r");
    if (!file) {
        printf("No previous data hath been found!\n");
        return;
    }

    while (fscanf(file, " %49[^,],%d,%f\n", store->medicines[store->count].name,
                  &store->medicines[store->count].quantity,
                  &store->medicines[store->count].price) == 3) {
        store->count++;
        if (store->count >= MAX_MEDICINES) {
            break;
        }
    }
    fclose(file);
    printf("The potions are restored from the ancient scrolls!\n");
}

int main() {
    struct Store myStore;
    initializeStore(&myStore);

    loadStoreData(&myStore);

    int choice;
    do {
        printf("\n=== Medieval Apothecary System ===\n");
        printf("1. Add Potion\n");
        printf("2. Display Potions\n");
        printf("3. Sell Potion\n");
        printf("4. Save Potions\n");
        printf("5. Exit\n");
        printf("What is thy command? ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addMedicine(&myStore);
                break;
            case 2:
                displayMedicines(&myStore);
                break;
            case 3:
                sellMedicine(&myStore);
                break;
            case 4:
                saveStoreData(&myStore);
                break;
            case 5:
                printf("Farewell! Until we meet again!\n");
                break;
            default:
                printf("That is not a valid choice, brave one!\n");
                break;
        }
    } while (choice != 5);

    return 0;
}