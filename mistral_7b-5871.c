//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: minimalist
#define MAX_ITEMS 50
#define MAX_NAME_LEN 20
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
} Item;

Item warehouse[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, int quantity) {
    if (num_items >= MAX_ITEMS) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse[num_items].name, name);
    warehouse[num_items].quantity = quantity;
    num_items++;
}

void delete_item(char *name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            num_items--;
            int j;
            for (j = i; j < num_items; j++) {
                warehouse[j] = warehouse[j + 1];
            }
            break;
        }
    }
    if (i == num_items) {
        printf("Item not found in warehouse.\n");
    }
}

void search_item(char *name) {
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            printf("Item %s found with quantity %d.\n", warehouse[i].name, warehouse[i].quantity);
            return;
        }
    }
    printf("Item not found in warehouse.\n");
}

int main() {
    add_item("Apple", 20);
    add_item("Banana", 15);
    add_item("Orange", 30);
    search_item("Apple");
    search_item("Mango");
    delete_item("Apple");
    search_item("Apple");
    return 0;
}