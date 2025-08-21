//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_GADGETS 10

typedef struct {
    char name[50];
    int status; // 0 = off, 1 = on
} Gadget;

typedef struct {
    Gadget gadgets[MAX_GADGETS];
    int count;
} Castle;

void initialize_castle(Castle *castle) {
    castle->count = 0;
    printf("Behold! The castle is now prepared for automation!\n");
}

void add_gadget(Castle *castle, const char *gadget_name) {
    if (castle->count >= MAX_GADGETS) {
        printf("Alas! The bard's song cannot hold more gadgets!\n");
        return;
    }
    strcpy(castle->gadgets[castle->count].name, gadget_name);
    castle->gadgets[castle->count].status = 0; // Start off
    castle->count++;
    printf("The enchanted %s hath been added to the castle!\n", gadget_name);
}

void toggle_gadget(Castle *castle, const char *gadget_name) {
    for (int i = 0; i < castle->count; i++) {
        if (strcmp(castle->gadgets[i].name, gadget_name) == 0) {
            castle->gadgets[i].status = !castle->gadgets[i].status;
            printf("The mystical %s is now %s!\n", gadget_name, castle->gadgets[i].status ? "lit" : "dark");
            return;
        }
    }
    printf("Alas! The %s is not in our castle's treasury!\n", gadget_name);
}

void display_gadgets(Castle *castle) {
    printf("Items within the castle:\n");
    for (int i = 0; i < castle->count; i++) {
        printf("- %s: %s\n", castle->gadgets[i].name, castle->gadgets[i].status ? "lit" : "dark");
    }
}

void summon_servant() {
    printf("A humble servant approaches, awaiting thy commands:\n");
}

int main() {
    Castle my_castle;
    initialize_castle(&my_castle);

    add_gadget(&my_castle, "Candelabrum");
    add_gadget(&my_castle, "Ballista");
    add_gadget(&my_castle, "Magic Mirror");

    summon_servant();

    int choice = -1;
    while (choice != 0) {
        printf("Choose thy action:\n");
        printf("1. Toggle gadget\n");
        printf("2. Display all gadgets\n");
        printf("3. Add a new gadget\n");
        printf("0. Leave the realm\n");
        printf("Thy choice: ");
        scanf("%d", &choice);
        
        if (choice == 1) {
            char gadget_name[50];
            printf("Which gadget dost thou wish to toggle? ");
            scanf("%s", gadget_name);
            toggle_gadget(&my_castle, gadget_name);
        } else if (choice == 2) {
            display_gadgets(&my_castle);
        } else if (choice == 3) {
            char new_gadget[50];
            printf("What is the name of the new gadget? ");
            scanf("%s", new_gadget);
            add_gadget(&my_castle, new_gadget);
        } else if (choice == 0) {
            printf("Fare thee well! The castle shall await thy return!\n");
        } else {
            printf("Thou hast entered an unknown command! Please reconsider.\n");
        }
    }

    return 0;
}