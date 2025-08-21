//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Potion {
    char name[50];
    char effect[100];
    int potency;
    struct Potion* next;
} Potion;

// Function to create a new potion
Potion* createPotion(const char* name, const char* effect, int potency) {
    Potion* newPotion = (Potion*)malloc(sizeof(Potion));
    if (newPotion) {
        strncpy(newPotion->name, name, sizeof(newPotion->name) - 1);
        strncpy(newPotion->effect, effect, sizeof(newPotion->effect) - 1);
        newPotion->potency = potency;
        newPotion->next = NULL;
    }
    return newPotion;
}

// Function to add a potion to the list
void addPotion(Potion** head, const char* name, const char* effect, int potency) {
    Potion* newPotion = createPotion(name, effect, potency);
    if (!newPotion) {
        printf("Failed to create a new potion!\n");
        return;
    }
    newPotion->next = *head;
    *head = newPotion;
    printf("Successfully added potion: %s\n", name);
}

// Function to display all potions
void displayPotions(Potion* head) {
    if (!head) {
        printf("No potions in the collection!\n");
        return;
    }
    printf("Potion Collection:\n");
    while (head) {
        printf("Name: %s, Effect: %s, Potency: %d\n", head->name, head->effect, head->potency);
        head = head->next;
    }
}

// Function to search for a potion by name
Potion* searchPotion(Potion* head, const char* name) {
    while (head) {
        if (strcmp(head->name, name) == 0) {
            return head;
        }
        head = head->next;
    }
    return NULL;
}

// Function to remove a potion by name
void removePotion(Potion** head, const char* name) {
    Potion* current = *head;
    Potion* prev = NULL;

    while (current) {
        if (strcmp(current->name, name) == 0) {
            if (prev) {
                prev->next = current->next;
            } else {
                *head = current->next;
            }
            free(current);
            printf("Potion '%s' removed successfully.\n", name);
            return;
        }
        prev = current;
        current = current->next;
    }
    printf("Potion '%s' not found!\n", name);
}

// Function to free the potion collection
void freePotions(Potion* head) {
    Potion* temp;
    while (head) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Main function
int main() {
    Potion* potionList = NULL;

    addPotion(&potionList, "Elixir of Life", "Grants eternal youth", 100);
    addPotion(&potionList, "Potion of Invisibility", "Turns the drinker invisible", 75);
    addPotion(&potionList, "Speed Potion", "Doubles the speed for 30 minutes", 50);

    displayPotions(potionList);

    const char* searchName = "Speed Potion";
    Potion* foundPotion = searchPotion(potionList, searchName);
    if (foundPotion) {
        printf("Found Potion: %s, Effect: %s, Potency: %d\n", 
               foundPotion->name, foundPotion->effect, foundPotion->potency);
    } else {
        printf("Potion '%s' not found!\n", searchName);
    }

    removePotion(&potionList, "Elixir of Life");
    displayPotions(potionList);

    freePotions(potionList);
    return 0;
}