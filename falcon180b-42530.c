//Falcon-180B DATASET v1.0 Category: Data mining ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 10
#define MAX_ATTRIBUTES 20

typedef struct {
    int id;
    char name[20];
    int category;
    int price;
    int quantity;
    int rating;
} item;

typedef struct {
    char name[20];
    int count;
} category;

typedef struct {
    char name[20];
    int count;
} attribute;

item items[MAX_ITEMS];
category categories[MAX_CATEGORIES];
attribute attributes[MAX_ATTRIBUTES];

void generate_data() {
    int i, j, k;
    srand(time(NULL));

    for (i = 0; i < MAX_ITEMS; i++) {
        items[i].id = i + 1;
        items[i].category = rand() % MAX_CATEGORIES;
        items[i].price = rand() % 100;
        items[i].quantity = rand() % 50;
        items[i].rating = rand() % 5;
    }

    for (i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].name[0] = 'A' + i;
        categories[i].name[1] = '\0';
        categories[i].count = 0;
    }

    for (i = 0; i < MAX_ATTRIBUTES; i++) {
        attributes[i].name[0] = 'A' + i;
        attributes[i].name[1] = '\0';
        attributes[i].count = 0;
    }

    for (i = 0; i < MAX_ITEMS; i++) {
        for (j = 0; j < MAX_CATEGORIES; j++) {
            if (items[i].category == j) {
                categories[j].count++;
            }
        }

        for (j = 0; j < MAX_ATTRIBUTES; j++) {
            if (items[i].price >= j * 10) {
                attributes[j].count++;
            }
        }
    }
}

void print_data() {
    int i, j;

    for (i = 0; i < MAX_CATEGORIES; i++) {
        printf("Category %s: %d items\n", categories[i].name, categories[i].count);
    }

    for (i = 0; i < MAX_ATTRIBUTES; i++) {
        printf("Attribute %s: %d items\n", attributes[i].name, attributes[i].count);
    }
}

int main() {
    generate_data();
    print_data();

    return 0;
}