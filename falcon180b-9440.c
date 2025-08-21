//Falcon-180B DATASET v1.0 Category: Data mining ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 10
#define MAX_CATEGORY_NAME_LENGTH 50

struct item {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int category;
};

struct category {
    char name[MAX_CATEGORY_NAME_LENGTH];
    int count;
};

void read_items(struct item *items, int num_items) {
    FILE *fp;
    char line[MAX_CATEGORY_NAME_LENGTH];
    int i = 0;

    fp = fopen("items.txt", "r");
    if (fp == NULL) {
        printf("Error: Could not open items file.\n");
        exit(1);
    }

    while (fgets(line, MAX_CATEGORY_NAME_LENGTH, fp)!= NULL) {
        strcpy(items[i].name, line);
        items[i].category = i % MAX_CATEGORIES;
        i++;
    }

    fclose(fp);
}

void count_categories(struct item *items, int num_items, struct category *categories) {
    int i;

    for (i = 0; i < MAX_CATEGORIES; i++) {
        categories[i].count = 0;
    }

    for (i = 0; i < num_items; i++) {
        categories[items[i].category].count++;
    }
}

void write_categories(struct category *categories) {
    int i;

    for (i = 0; i < MAX_CATEGORIES; i++) {
        if (categories[i].count > 0) {
            printf("Category %d: %d items\n", i, categories[i].count);
        }
    }
}

int main() {
    struct item items[MAX_ITEMS];
    struct category categories[MAX_CATEGORIES];

    read_items(items, MAX_ITEMS);
    count_categories(items, MAX_ITEMS, categories);
    write_categories(categories);

    return 0;
}