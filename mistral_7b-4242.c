//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PRODUCTS 100
#define MAX_CHAR 50
#define INVENTORY_MAGIC 12345

typedef struct {
 char name[MAX_CHAR];
 int stock;
 int max_stock;
} Product;

typedef struct {
 Product products[MAX_PRODUCTS];
 int inventory_magic;
 int num_products;
} Inventory;

void init_inventory(Inventory *inv) {
 inv->inventory_magic = INVENTORY_MAGIC;
 inv->num_products = 0;
}

int add_product(Inventory *inv, const char *name, int max_stock) {
 int i;

 for (i = 0; i < inv->num_products; i++) {
 if (strcmp(inv->products[i].name, name) == 0) {
 printf("Error: Product already exists!\n");
 return 0;
 }
 }

 inv->products[inv->num_products].max_stock = max_stock;
 strcpy(inv->products[inv->num_products].name, name);
 inv->products[inv->num_products].stock = 0;
 inv->num_products++;

 printf("Product '%s' added successfully.\n", name);
 return 1;
}

void remove_product(Inventory *inv, const char *name) {
 int i;
 int j;

 for (i = 0; i < inv->num_products; i++) {
 if (strcmp(inv->products[i].name, name) == 0) {
 for (j = i; j < inv->num_products - 1; j++) {
 inv->products[j] = inv->products[j + 1];
 }
 inv->num_products--;
 printf("Product '%s' removed successfully.\n", name);
 return;
 }
 }

 printf("Error: Product not found!\n");
}

void display_inventory(Inventory inv) {
 int i;

 printf("Current inventory:\n");
 printf("--------------------\n");

 for (i = 0; i < inv.num_products; i++) {
 printf("%s: Stock %d, Max Stock %d\n", inv.products[i].name, inv.products[i].stock, inv.products[i].max_stock);
 }
}

int main(void) {
 Inventory inv;
 init_inventory(&inv);

 add_product(&inv, "Widget", 20);
 add_product(&inv, "Gizmo", 15);
 add_product(&inv, "Thingamajig", 30);

 display_inventory(inv);

 remove_product(&inv, "Gizmo");

 display_inventory(inv);

 return 0;
}