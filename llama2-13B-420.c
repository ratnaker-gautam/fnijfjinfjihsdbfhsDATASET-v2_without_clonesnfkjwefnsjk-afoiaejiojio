//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define EBOOK_NAME "The Secret Life of Ceebooks"
#define EBOOK_AUTHOR "Prof. Dr. Ceebookstein"
#define EBOOK_PAGES 1000

typedef struct {
    char *name;
    int age;
    float height;
} ceebook_user_t;

ceebook_user_t users[] = {
    {"Alice", 25, 165.5},
    {"Bob", 30, 178.2},
    {"Charlie", 35, 181.3},
    {"David", 20, 160.1},
    {"Eve", 22, 155.6}
};

void ceebook_init(void) {
    srand(time(NULL));
    for (int i = 0; i < sizeof(users) / sizeof(ceebook_user_t); i++) {
        users[i].height += (rand() % 10) - 5;
    }
}

void ceebook_render(void) {
    for (int i = 0; i < sizeof(users) / sizeof(ceebook_user_t); i++) {
        printf("User %d: %s (%d years old, %f meters tall)\n", i, users[i].name, users[i].age, users[i].height);
    }
}

void ceebook_turn_page(int page) {
    if (page < EBOOK_PAGES) {
        printf("Page %d of %d: %s\n", page, EBOOK_PAGES, EBOOK_NAME);
    } else {
        printf("You have reached the end of the ebook!\n");
    }
}

int main(void) {
    ceebook_init();
    ceebook_render();
    for (int i = 0; i < EBOOK_PAGES; i++) {
        ceebook_turn_page(i);
    }
    return 0;
}