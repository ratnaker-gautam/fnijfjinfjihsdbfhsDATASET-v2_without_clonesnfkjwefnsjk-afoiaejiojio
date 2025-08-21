//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: protected
#define MAX_PRODUCTS 100
#define ERROR_SUCCESS 0
#define ERROR_FULL 1
#define ERROR_EMPTY 2
#define ERROR_INVALID_INDEX 3

typedef struct {
    char name[50];
    int quantity;
} Product;

Product inventory[MAX_PRODUCTS];
int index = 0;

void add_product(const char* name, int quantity) {
    if (index >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }
    strcpy(inventory[index].name, name);
    inventory[index].quantity = quantity;
    index++;
}

void remove_product(int index) {
    if (index < 0 || index >= MAX_PRODUCTS) {
        printf("Error: Invalid index.\n");
        return;
    }
    if (inventory[index].quantity <= 0) {
        printf("Error: Product not found.\n");
        return;
    }
    inventory[index].quantity--;
}

void display_inventory() {
    for (int i = 0; i < index; i++) {
        printf("Product: %s, Quantity: %d\n", inventory[i].name, inventory[i].quantity);
    }
}

int main() {
    add_product("Apple", 10);
    add_product("Banana", 5);
    add_product("Orange", 7);

    display_inventory();

    remove_product(1);

    display_inventory();

    remove_product(5); // invalid index

    return 0;
}