//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_VALUE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char value[MAX_VALUE_LENGTH];
} item_t;

item_t items[MAX_ITEMS];
int num_items = 0;

void add_item(char *name, char *value) {
    if (num_items >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }

    strcpy(items[num_items].name, name);
    strcpy(items[num_items].value, value);

    num_items++;
}

void print_items() {
    printf("Name\tValue\n");

    for (int i = 0; i < num_items; i++) {
        printf("%s\t%s\n", items[i].name, items[i].value);
    }
}

void save_items(char *filename) {
    FILE *f = fopen(filename, "w");

    if (f == NULL) {
        printf("Error: Could not save items to file.\n");
        return;
    }

    for (int i = 0; i < num_items; i++) {
        fprintf(f, "%s\t%s\n", items[i].name, items[i].value);
    }

    fclose(f);
}

void load_items(char *filename) {
    FILE *f = fopen(filename, "r");

    if (f == NULL) {
        printf("Error: Could not load items from file.\n");
        return;
    }

    char line[MAX_NAME_LENGTH + MAX_VALUE_LENGTH + 3]; // +3 for \r\n\0
    while (fgets(line, MAX_NAME_LENGTH + MAX_VALUE_LENGTH + 2, f)!= NULL) {
        line[strcspn(line, "\r\n")] = '\0'; // Remove newline character

        char *name = strtok(line, "\t");
        char *value = strtok(NULL, "\t");

        add_item(name, value);
    }

    fclose(f);
}

int main() {
    add_item("Apples", "12");
    add_item("Oranges", "6");
    add_item("Bananas", "8");

    print_items();

    save_items("items.txt");

    load_items("items.txt");

    print_items();

    return 0;
}