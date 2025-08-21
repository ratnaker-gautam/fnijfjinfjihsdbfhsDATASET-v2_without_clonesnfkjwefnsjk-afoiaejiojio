//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: mathematical
#define MAX_ITEMS 50
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock[MAX_QUANTITY];
    int total_stock;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Store;

void initialize_store(Store* store) {
    store->num_items = 0;
}

void add_item(Store* store, const char* name, int initial_stock) {
    if (store->num_items >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(store->items[store->num_items].name, name);
    store->items[store->num_items].total_stock = initial_stock;
    store->num_items++;
}

void remove_item(Store* store, const char* name) {
    int i;

    for (i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            for (int j = i; j < store->num_items - 1; j++) {
                store->items[j] = store->items[j + 1];
            }
            store->num_items--;
            break;
        }
    }

    if (i == store->num_items) {
        printf("Error: Item not found in the store.\n");
    }
}

void display_store(const Store* store) {
    printf("Store Inventory:\n");

    for (int i = 0; i < store->num_items; i++) {
        printf("%s: %d\n", store->items[i].name, store->items[i].total_stock);
    }
}

void update_stock(Store* store, const char* name, int quantity_change) {
    int i;

    for (i = 0; i < store->num_items; i++) {
        if (strcmp(store->items[i].name, name) == 0) {
            store->items[i].total_stock += quantity_change;
            break;
        }
    }

    if (i == store->num_items) {
        printf("Error: Item not found in the store.\n");
    }
}

int main() {
    Store my_store;
    initialize_store(&my_store);

    add_item(&my_store, "Aspirin", 50);
    add_item(&my_store, "Paracetamol", 30);
    add_item(&my_store, "Ibuprofen", 20);

    display_store(&my_store);

    update_stock(&my_store, "Aspirin", 10);
    update_stock(&my_store, "Paracetamol", -5);

    display_store(&my_store);

    remove_item(&my_store, "Ibuprofen");

    display_store(&my_store);

    return 0;
}