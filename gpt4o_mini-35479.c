//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ANIMALS 20
#define MAX_NAME_LENGTH 30

typedef struct Animal {
    char name[MAX_NAME_LENGTH];
    struct Animal* next;
} Animal;

typedef struct {
    Animal* head;
} Node;

typedef struct {
    Node adjList[MAX_ANIMALS];
    int numOfAnimals;
} Graph;

void initGraph(Graph* g) {
    g->numOfAnimals = 0;
    for (int i = 0; i < MAX_ANIMALS; i++) {
        g->adjList[i].head = NULL;
    }
}

int addAnimal(Graph* g, const char* name) {
    if (g->numOfAnimals >= MAX_ANIMALS) {
        printf("Oh no! The animal kingdom is full!\n");
        return -1;
    }

    strcpy(g->adjList[g->numOfAnimals].head->name, name);
    g->numOfAnimals++;
    return g->numOfAnimals - 1;
}

void addFriendship(Graph* g, int animal1, int animal2) {
    if (animal1 >= g->numOfAnimals || animal2 >= g->numOfAnimals) {
        printf("Oops! One of the animals doesn't exist!\n");
        return;
    }
    
    Animal* newFriend = (Animal*)malloc(sizeof(Animal));
    strcpy(newFriend->name, g->adjList[animal2].head->name);
    newFriend->next = g->adjList[animal1].head;
    g->adjList[animal1].head = newFriend;

    // Uncomment these lines to make it a bidirectional friendship!
    /*
    Animal* newFriend2 = (Animal*)malloc(sizeof(Animal));
    strcpy(newFriend2->name, g->adjList[animal1].head->name);
    newFriend2->next = g->adjList[animal2].head;
    g->adjList[animal2].head = newFriend2;
    */
}

void printFriendships(Graph* g) {
    for (int i = 0; i < g->numOfAnimals; i++) {
        printf("%s's friends: ", g->adjList[i].head->name);
        Animal* curr = g->adjList[i].head;
        while (curr) {
            printf("%s ", curr->name);
            curr = curr->next;
        }
        printf("\n");
    }
}

void cleanupGraph(Graph* g) {
    for (int i = 0; i < g->numOfAnimals; i++) {
        Animal* curr = g->adjList[i].head;
        while (curr) {
            Animal* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
}

int main() {
    Graph animalKingdom;
    initGraph(&animalKingdom);

    printf("Welcome to the Animal Kingdom!\n");
    
    // Adding some curious animals to our kingdom
    addAnimal(&animalKingdom, "Lion");
    addAnimal(&animalKingdom, "Tiger");
    addAnimal(&animalKingdom, "Bear");
    addAnimal(&animalKingdom, "Monkey");
    addAnimal(&animalKingdom, "Elephant");

    // Establishing friendships
    addFriendship(&animalKingdom, 0, 1); // Lion -> Tiger
    addFriendship(&animalKingdom, 1, 2); // Tiger -> Bear
    addFriendship(&animalKingdom, 0, 3); // Lion -> Monkey
    addFriendship(&animalKingdom, 2, 3); // Bear -> Monkey
    addFriendship(&animalKingdom, 4, 1); // Elephant -> Tiger

    // Print friendships
    printFriendships(&animalKingdom);

    // Clean up memory
    cleanupGraph(&animalKingdom);

    printf("The Animal Kingdom bids you farewell!\n");
    return 0;
}