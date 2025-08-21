//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 1000
#define MAX_ITEMS 10000

typedef struct user {
    int id;
    char name[20];
    int age;
    int gender;
    int items[MAX_ITEMS];
} user_t;

typedef struct item {
    int id;
    char name[20];
    int price;
} item_t;

user_t users[MAX_USERS];
item_t items[MAX_ITEMS];

void add_user(user_t *user, int id, char *name, int age, int gender) {
    user->id = id;
    strcpy(user->name, name);
    user->age = age;
    user->gender = gender;
}

void add_item(item_t *item, int id, char *name, int price) {
    item->id = id;
    strcpy(item->name, name);
    item->price = price;
}

void purchase(user_t *user, item_t *item) {
    int i;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (user->items[i] == 0) {
            user->items[i] = item->id;
            break;
        }
    }
    if (i == MAX_ITEMS) {
        printf("Error: User already has maximum number of items\n");
        return;
    }
    item->price *= (rand() % 2) ? 2 : 1;
    printf("User %d purchased item %d for %d\n", user->id, item->id, item->price);
}

int main() {
    int i, j, k;
    srand(time(NULL));

    for (i = 0; i < MAX_USERS; i++) {
        user_t *user = &users[i];
        add_user(user, i, "User", 25, (rand() % 2) ? 1 : 0);
    }

    for (j = 0; j < MAX_ITEMS; j++) {
        item_t *item = &items[j];
        add_item(item, j, "Item", (rand() % 100) + 1);
    }

    for (k = 0; k < MAX_USERS; k++) {
        user_t *user = &users[k];
        for (int i = 0; i < MAX_ITEMS; i++) {
            item_t *item = &items[i];
            purchase(user, item);
        }
    }

    return 0;
}