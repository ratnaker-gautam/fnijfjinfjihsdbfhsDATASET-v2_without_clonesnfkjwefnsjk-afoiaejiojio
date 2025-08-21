//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
#define WAREHOUSE_SIZE 100
#define MAX_ITEMS 1000

struct item {
    int id;
    char name[32];
    int quantity;
};

struct warehouse {
    struct item items[MAX_ITEMS];
    int count;
};

struct warehouse warehouse;

void init_warehouse() {
    warehouse.count = 0;
}

int add_item(int id, char *name, int quantity) {
    if (warehouse.count == MAX_ITEMS) {
        return -1;
    }
    warehouse.items[warehouse.count].id = id;
    strcpy(warehouse.items[warehouse.count].name, name);
    warehouse.items[warehouse.count].quantity = quantity;
    warehouse.count++;
    return 0;
}

int remove_item(int id, int quantity) {
    int i;
    for (i = 0; i < warehouse.count; i++) {
        if (warehouse.items[i].id == id) {
            if (warehouse.items[i].quantity < quantity) {
                return -1;
            }
            warehouse.items[i].quantity -= quantity;
            if (warehouse.items[i].quantity == 0) {
                warehouse.count--;
                for (; i < warehouse.count; i++) {
                    warehouse.items[i] = warehouse.items[i + 1];
                }
            }
            return 0;
        }
    }
    return -1;
}

int get_item_quantity(int id) {
    int i;
    for (i = 0; i < warehouse.count; i++) {
        if (warehouse.items[i].id == id) {
            return warehouse.items[i].quantity;
        }
    }
    return -1;
}

void print_warehouse() {
    int i;
    for (i = 0; i < warehouse.count; i++) {
        printf("%d %s %d\n", warehouse.items[i].id, warehouse.items[i].name, warehouse.items[i].quantity);
    }
}

int main() {
    init_warehouse();
    add_item(1, "Item 1", 10);
    add_item(2, "Item 2", 20);
    add_item(3, "Item 3", 30);
    print_warehouse();
    remove_item(2, 10);
    print_warehouse();
    return 0;
}