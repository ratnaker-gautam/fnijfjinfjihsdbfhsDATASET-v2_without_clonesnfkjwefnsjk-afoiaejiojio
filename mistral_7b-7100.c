//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: retro
#define MAX_PRODUCTS 10
#define PRODUCT_NAME_LENGTH 20
#define PRODUCT_PRICE_LENGTH 10

typedef struct {
    char name[PRODUCT_NAME_LENGTH];
    float price;
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(const char *name, float price, int quantity) {
    if (num_products < MAX_PRODUCTS) {
        strcpy(inventory[num_products].name, name);
        inventory[num_products].price = price;
        inventory[num_products].quantity = quantity;
        num_products++;
    } else {
        printf("Inventory is full!\n");
    }
}

void remove_product(const char *name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            num_products--;
            for (int j = i; j < num_products; j++) {
                inventory[j] = inventory[j + 1];
            }
            break;
        }
    }
    if (i == num_products) {
        printf("Product not found!\n");
    }
}

void display_inventory() {
    int i;
    printf("Product Inventory\n");
    for (i = 0; i < num_products; i++) {
        printf("%s\t%.2f\t%d\n", inventory[i].name, inventory[i].price, inventory[i].quantity);
    }
}

int main() {
    add_product("Apple", 0.5, 20);
    add_product("Banana", 0.6, 15);
    add_product("Orange", 0.7, 12);
    display_inventory();
    remove_product("Banana");
    display_inventory();
    add_product("Grapes", 0.8, 8);
    display_inventory();
    return 0;
}