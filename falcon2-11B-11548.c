//Falcon2-11B DATASET v1.0 Category: Medical Store Management System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

struct Medicine {
    char name[100];
    int price;
    int quantity;
    bool is_stocked;
};

struct Medicine* create_medicine(char name[], int price, int quantity, bool is_stocked) {
    struct Medicine* medicine = malloc(sizeof(struct Medicine));
    if (medicine == NULL) {
        printf("Memory allocation failed.\n");
        return NULL;
    }
    strcpy(medicine->name, name);
    medicine->price = price;
    medicine->quantity = quantity;
    medicine->is_stocked = is_stocked;
    return medicine;
}

void display_medicine(struct Medicine* medicine) {
    printf("Name: %s\n", medicine->name);
    printf("Price: %.2f\n", medicine->price);
    printf("Quantity: %d\n", medicine->quantity);
    printf("Is Stocked: %s\n", medicine->is_stocked? "Yes" : "No");
}

void add_medicine(struct Medicine* medicines, struct Medicine* medicine) {
    if (medicine->quantity <= 0) {
        printf("Invalid quantity. Medicine cannot be added.\n");
        return;
    }
    if (medicines == NULL) {
        printf("No medicines to add.\n");
        return;
    }
    int index = -1;
    for (int i = 0; i < sizeof(medicines); i++) {
        if (strcmp(medicines[i].name, medicine->name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }
    medicines[index] = *medicine;
    medicine->quantity -= 1;
    printf("Medicine '%s' added successfully.\n", medicine->name);
}

void remove_medicine(struct Medicine* medicines, struct Medicine* medicine) {
    if (medicine->quantity <= 0) {
        printf("Invalid quantity. Medicine cannot be removed.\n");
        return;
    }
    int index = -1;
    for (int i = 0; i < sizeof(medicines); i++) {
        if (strcmp(medicines[i].name, medicine->name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }
    medicines[index] = *medicine;
    medicine->quantity -= 1;
    printf("Medicine '%s' removed successfully.\n", medicine->name);
}

void update_medicine(struct Medicine* medicines, struct Medicine* medicine) {
    int index = -1;
    for (int i = 0; i < sizeof(medicines); i++) {
        if (strcmp(medicines[i].name, medicine->name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }
    medicines[index] = *medicine;
    printf("Medicine '%s' updated successfully.\n", medicine->name);
}

void sell_medicine(struct Medicine* medicines, struct Medicine* medicine) {
    if (medicine->quantity <= 0) {
        printf("Medicine cannot be sold as it is out of stock.\n");
        return;
    }
    int index = -1;
    for (int i = 0; i < sizeof(medicines); i++) {
        if (strcmp(medicines[i].name, medicine->name) == 0) {
            index = i;
            break;
        }
    }
    if (index == -1) {
        printf("Medicine not found.\n");
        return;
    }
    medicine->quantity -= 1;
    printf("Medicine '%s' sold successfully.\n", medicine->name);
}

void restock_medicine(struct Medicine* medicines, struct Medicine* medicine) {
    if (medicine->quantity > 0) {
        medicine->quantity += 1;
        printf("Medicine '%s' restocked successfully.\n", medicine->name);
    } else {
        printf("Medicine '%s' cannot be restocked as it is already in stock.\n", medicine->name);
    }
}

void print_menu() {
    printf("1. Add Medicine\n");
    printf("2. Remove Medicine\n");
    printf("3. Update Medicine\n");
    printf("4. Sell Medicine\n");
    printf("5. Restock Medicine\n");
    printf("0. Exit\n");
}

int main() {
    struct Medicine medicines[100];
    struct Medicine medicine;

    int choice = 0;
    while (choice!= 0) {
        print_menu();
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Medicine Name: ");
                scanf("%s", medicine.name);
                printf("Enter Medicine Price: ");
                scanf("%d", &medicine.price);
                printf("Enter Medicine Quantity: ");
                scanf("%d", &medicine.quantity);
                printf("Enter Medicine is Stocked: ");
                scanf("%s", medicine.is_stocked? "Yes" : "No");
                medicine.is_stocked = (bool) medicine.is_stocked;
                medicine.price = medicine.price * 0.02;
                add_medicine(medicines, &medicine);
                break;
            case 2:
                printf("Enter Medicine Name: ");
                scanf("%s", medicine.name);
                remove_medicine(medicines, &medicine);
                break;
            case 3:
                printf("Enter Medicine Name: ");
                scanf("%s", medicine.name);
                update_medicine(medicines, &medicine);
                break;
            case 4:
                printf("Enter Medicine Name: ");
                scanf("%s", medicine.name);
                sell_medicine(medicines, &medicine);
                break;
            case 5:
                printf("Enter Medicine Name: ");
                scanf("%s", medicine.name);
                restock_medicine(medicines, &medicine);
                break;
            case 0:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}