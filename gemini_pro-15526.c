//GEMINI-pro DATASET v1.0 Category: Cat Language Translator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATS 100
#define MAX_CAT_NAME_LEN 20

struct cat {
    char name[MAX_CAT_NAME_LEN];
    int age;
    char color[MAX_CAT_NAME_LEN];
    char breed[MAX_CAT_NAME_LEN];
};

struct cat_list {
    struct cat cats[MAX_CATS];
    int num_cats;
};

void add_cat(struct cat_list *list, struct cat *cat) {
    if (list->num_cats >= MAX_CATS) {
        printf("Error: cannot add more cats to the list.\n");
        return;
    }
    list->cats[list->num_cats++] = *cat;
}

void print_cat_list(struct cat_list *list) {
    for (int i = 0; i < list->num_cats; i++) {
        printf("Cat %d:\n", i + 1);
        printf("    Name: %s\n", list->cats[i].name);
        printf("    Age: %d\n", list->cats[i].age);
        printf("    Color: %s\n", list->cats[i].color);
        printf("    Breed: %s\n", list->cats[i].breed);
        printf("\n");
    }
}

int main() {
    struct cat_list list;
    list.num_cats = 0;

    // Create some cats.
    struct cat cat1 = {"Whiskers", 5, "white", "Persian"};
    struct cat cat2 = {"Mittens", 3, "black", "Domestic Shorthair"};
    struct cat cat3 = {"Shadow", 7, "gray", "Abyssinian"};

    // Add the cats to the list.
    add_cat(&list, &cat1);
    add_cat(&list, &cat2);
    add_cat(&list, &cat3);

    // Print the list of cats.
    print_cat_list(&list);

    return 0;
}