//Falcon-180B DATASET v1.0 Category: Data mining ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ITEMS 100000
#define MAX_CATEGORIES 100
#define MAX_CATEGORY_LEN 50
#define MAX_ITEM_LEN 100

typedef struct {
    char name[MAX_CATEGORY_LEN];
    int count;
} category_t;

typedef struct {
    char name[MAX_ITEM_LEN];
    int count;
    int category_id;
} item_t;

category_t categories[MAX_CATEGORIES];
item_t items[MAX_ITEMS];

int num_categories = 0;
int num_items = 0;

void read_categories(FILE *fp) {
    char line[MAX_CATEGORY_LEN];
    while (fgets(line, MAX_CATEGORY_LEN, fp)!= NULL) {
        if (num_categories >= MAX_CATEGORIES) {
            printf("Error: too many categories.\n");
            exit(1);
        }
        strcpy(categories[num_categories].name, line);
        categories[num_categories].count = 0;
        num_categories++;
    }
}

void read_items(FILE *fp) {
    char line[MAX_ITEM_LEN];
    while (fgets(line, MAX_ITEM_LEN, fp)!= NULL) {
        if (num_items >= MAX_ITEMS) {
            printf("Error: too many items.\n");
            exit(1);
        }
        strcpy(items[num_items].name, line);
        items[num_items].count = 0;
        int category_id = -1;
        for (int i = 0; i < num_categories; i++) {
            if (strcmp(categories[i].name, line) == 0) {
                category_id = i;
                break;
            }
        }
        if (category_id == -1) {
            printf("Error: unknown category.\n");
            exit(1);
        }
        items[num_items].category_id = category_id;
        num_items++;
    }
}

void count_items(item_t *items, int num_items) {
    for (int i = 0; i < num_items; i++) {
        categories[items[i].category_id].count++;
    }
}

void print_categories(category_t *categories, int num_categories) {
    printf("Category\tCount\n");
    for (int i = 0; i < num_categories; i++) {
        printf("%s\t%d\n", categories[i].name, categories[i].count);
    }
}

int main() {
    FILE *fp;
    fp = fopen("data.txt", "r");
    if (fp == NULL) {
        printf("Error: cannot open data file.\n");
        exit(1);
    }
    read_categories(fp);
    read_items(fp);
    fclose(fp);
    count_items(items, num_items);
    print_categories(categories, num_categories);
    return 0;
}