//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 10
#define MAX_NAME_LENGTH 30

// Structure to represent a character in the play
typedef struct Character {
    char name[MAX_NAME_LENGTH];
} Character;

// Structure to represent a graph
typedef struct Graph {
    int adjMatrix[MAX_CHARACTERS][MAX_CHARACTERS];
    Character characters[MAX_CHARACTERS];
    int numCharacters;
} Graph;

// Function to initialize graph
void initGraph(Graph *g) {
    g->numCharacters = 0;
    for (int i = 0; i < MAX_CHARACTERS; i++) {
        for (int j = 0; j < MAX_CHARACTERS; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

// Function to add character
void addCharacter(Graph *g, const char* name) {
    if (g->numCharacters < MAX_CHARACTERS) {
        strcpy(g->characters[g->numCharacters].name, name);
        g->numCharacters++;
    } else {
        printf("Cannot add more characters!\n");
    }
}

// Function to add relationship (edge)
void addRelationship(Graph *g, const char* name1, const char* name2) {
    int index1 = -1, index2 = -1;

    // Find indexes of the characters
    for (int i = 0; i < g->numCharacters; i++) {
        if (strcmp(g->characters[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(g->characters[i].name, name2) == 0) {
            index2 = i;
        }
    }

    // If both characters are found, create an edge
    if (index1 != -1 && index2 != -1) {
        g->adjMatrix[index1][index2] = 1;
        g->adjMatrix[index2][index1] = 1; // Undirected graph
    } else {
        printf("One of the characters not found!\n");
    }
}

// Function to display relationships
void displayRelationships(Graph *g) {
    printf("Character Relationships:\n");
    for (int i = 0; i < g->numCharacters; i++) {
        printf("%s is connected with: ", g->characters[i].name);
        for (int j = 0; j < g->numCharacters; j++) {
            if (g->adjMatrix[i][j] == 1) {
                printf("%s ", g->characters[j].name);
            }
        }
        printf("\n");
    }
}

int main() {
    Graph g;
    initGraph(&g);

    // Adding characters
    addCharacter(&g, "Romeo");
    addCharacter(&g, "Juliet");
    addCharacter(&g, "Mercutio");
    addCharacter(&g, "Tybalt");
    addCharacter(&g, "Benvolio");
    addCharacter(&g, "Nurse");

    // Adding relationships
    addRelationship(&g, "Romeo", "Juliet");
    addRelationship(&g, "Romeo", "Mercutio");
    addRelationship(&g, "Benvolio", "Mercutio");
    addRelationship(&g, "Tybalt", "Juliet");
    addRelationship(&g, "Nurse", "Juliet");
    
    // Displaying relationships
    displayRelationships(&g);

    return 0;
}