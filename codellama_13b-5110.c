//Code Llama-13B DATASET v1.0 Category: Medical Store Management System ; Style: curious
/*
 * Medical Store Management System
 *
 * This program allows users to manage inventory and sales for a medical store.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INVENTORY 100
#define MAX_SALES 100

struct inventory_item {
    char name[20];
    int quantity;
    float price;
};

struct sale {
    char patient_name[20];
    char medicine_name[20];
    float price;
};

void add_inventory(struct inventory_item items[], int* inventory_size, char* name, int quantity, float price) {
    int index = *inventory_size;
    strcpy(items[index].name, name);
    items[index].quantity = quantity;
    items[index].price = price;
    *inventory_size = *inventory_size + 1;
}

void remove_inventory(struct inventory_item items[], int* inventory_size, char* name, int quantity) {
    int index = 0;
    while (index < *inventory_size) {
        if (strcmp(items[index].name, name) == 0 && items[index].quantity >= quantity) {
            items[index].quantity -= quantity;
            break;
        }
        index++;
    }
}

void sell_medicine(struct inventory_item items[], int* inventory_size, char* patient_name, char* medicine_name, float price) {
    int index = 0;
    while (index < *inventory_size) {
        if (strcmp(items[index].name, medicine_name) == 0) {
            items[index].quantity -= 1;
            struct sale sale;
            strcpy(sale.patient_name, patient_name);
            strcpy(sale.medicine_name, medicine_name);
            sale.price = price;
            struct sale sales[MAX_SALES];
            int sales_size = 0;
            sales[sales_size] = sale;
            sales_size++;
            break;
        }
        index++;
    }
}

int main() {
    struct inventory_item items[MAX_INVENTORY];
    int inventory_size = 0;
    add_inventory(items, &inventory_size, "Paracetamol", 100, 10.00);
    add_inventory(items, &inventory_size, "Ibuprofen", 50, 12.00);
    add_inventory(items, &inventory_size, "Antibiotics", 20, 20.00);
    remove_inventory(items, &inventory_size, "Paracetamol", 20);
    sell_medicine(items, &inventory_size, "John Doe", "Paracetamol", 10.00);
    return 0;
}