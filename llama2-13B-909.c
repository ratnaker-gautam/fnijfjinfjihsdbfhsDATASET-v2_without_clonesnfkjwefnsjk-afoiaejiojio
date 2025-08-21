//LLAMA2-13B DATASET v1.0 Category: Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_STR_LEN 1024
#define MAX_INT 2147483647

typedef struct {
    int num;
    char str[MAX_STR_LEN];
} person;

void init_person(person *p) {
    p->num = 0;
    memset(p->str, 0, MAX_STR_LEN);
}

void add_name(person *p, char *name) {
    int len = strlen(name);
    if (len > MAX_STR_LEN) {
        len = MAX_STR_LEN;
    }
    memcpy(p->str, name, len);
    p->str[len] = '\0';
    p->num++;
}

void print_person(person *p) {
    printf("Person %d: %s\n", p->num, p->str);
}

int main() {
    person p1, p2, p3;

    init_person(&p1);
    init_person(&p2);
    init_person(&p3);

    add_name(&p1, "Alice");
    add_name(&p2, "Bob");
    add_name(&p3, "Charlie");

    print_person(&p1);
    print_person(&p2);
    print_person(&p3);

    int choice;
    do {
        printf("Choose a person to add a name to (1, 2, or 3): ");
        scanf("%d", &choice);

        if (choice == 1) {
            add_name(&p1, "Eve");
        } else if (choice == 2) {
            add_name(&p2, "David");
        } else if (choice == 3) {
            add_name(&p3, "Emma");
        }

        print_person(&p1);
        print_person(&p2);
        print_person(&p3);
    } while (1);

    return 0;
}