//LLAMA2-13B DATASET v1.0 Category: Game ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 5
#define MAX_COINS 5

typedef struct item {
    char name[20];
    int price;
} item_t;

typedef struct vending_machine {
    item_t items[MAX_ITEMS];
    int item_count;
    int coin_count;
} vending_machine_t;

void init_vending_machine(vending_machine_t *vm) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        vm->items[i].name[0] = '\0';
        vm->items[i].price = 0;
    }
    vm->item_count = 0;
    vm->coin_count = 0;
}

void add_item(vending_machine_t *vm, char *name, int price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(vm->items[i].name, name) == 0) {
            vm->items[i].price = price;
            return;
        }
    }
    printf("Error: Item not found\n");
}

void dispense(vending_machine_t *vm, int item_index) {
    if (item_index >= 0 && item_index < MAX_ITEMS) {
        int item_price = vm->items[item_index].price;
        int change = vm->coin_count - item_price;
        if (change > 0) {
            printf("Change: %d\n", change);
        }
        printf("Dispensed: %s\n", vm->items[item_index].name);
        vm->item_count--;
        vm->coin_count -= item_price;
    } else {
        printf("Error: Invalid item index\n");
    }
}

int main() {
    vending_machine_t vm;
    init_vending_machine(&vm);

    // Add some items
    add_item(&vm, "Snack 1", 50);
    add_item(&vm, "Snack 2", 75);
    add_item(&vm, "Drink", 100);

    // Dispense items
    dispense(&vm, 0);
    dispense(&vm, 1);
    dispense(&vm, 2);

    // Check for remaining balance
    int balance = vm.coin_count;
    printf("Balance: %d\n", balance);

    return 0;
}