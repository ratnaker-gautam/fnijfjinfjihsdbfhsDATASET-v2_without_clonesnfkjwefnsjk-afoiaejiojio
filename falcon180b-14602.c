//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_ITEMS 100

struct item{
    char name[50];
    int quantity;
    float price;
};

struct item inventory[MAX_ITEMS];
int num_items = 0;

void add_item(char* name, int quantity, float price){
    if(num_items >= MAX_ITEMS){
        printf("Inventory full.\n");
        return;
    }
    strcpy(inventory[num_items].name, name);
    inventory[num_items].quantity = quantity;
    inventory[num_items].price = price;
    num_items++;
}

void display_inventory(){
    printf("Item Name\tQuantity\tPrice\n");
    for(int i=0; i<num_items; i++){
        printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

void search_item(char* name){
    for(int i=0; i<num_items; i++){
        if(strcmp(inventory[i].name, name) == 0){
            printf("Item found:\n");
            printf("Item Name: %s\n", inventory[i].name);
            printf("Quantity: %d\n", inventory[i].quantity);
            printf("Price: $.2f\n");
            return;
        }
    }
    printf("Item not found.\n");
}

void update_item(char* name, int quantity, float price){
    for(int i=0; i<num_items; i++){
        if(strcmp(inventory[i].name, name) == 0){
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            printf("Item updated.\n");
            return;
        }
    }
    printf("Item not found.\n");
}

void delete_item(char* name){
    for(int i=0; i<num_items; i++){
        if(strcmp(inventory[i].name, name) == 0){
            for(int j=i; j<num_items-1; j++){
                strcpy(inventory[j].name, inventory[j+1].name);
                inventory[j].quantity = inventory[j+1].quantity;
                inventory[j].price = inventory[j+1].price;
            }
            num_items--;
            printf("Item deleted.\n");
            return;
        }
    }
    printf("Item not found.\n");
}

int main(){
    add_item("Apple", 10, 1.50);
    add_item("Banana", 20, 0.75);
    add_item("Orange", 5, 1.00);

    display_inventory();

    search_item("Banana");

    update_item("Apple", 15, 1.25);

    delete_item("Orange");

    display_inventory();

    return 0;
}