//GPT-4o-mini DATASET v1.0 Category: Graph representation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARACTERS 10

typedef struct Character {
    char name[30];
    int relationship_score[MAX_CHARACTERS];
} Character;

typedef struct Graph {
    Character characters[MAX_CHARACTERS];
    int num_characters;
} Graph;

// Function to initialize the graph
void initializeGraph(Graph *g) {
    g->num_characters = 0;
    for(int i = 0; i < MAX_CHARACTERS; i++) {
        for(int j = 0; j < MAX_CHARACTERS; j++) {
            g->characters[i].relationship_score[j] = 0; // Initializing scores to 0
        }
    }
}

// Function to add a character to the graph
void addCharacter(Graph *g, const char *name) {
    if(g->num_characters < MAX_CHARACTERS) {
        strcpy(g->characters[g->num_characters].name, name);
        g->num_characters++;
    } else {
        printf("Exceeds maximum number of characters!\n");
    }
}

// Function to establish a relationship (edge) between two characters
void addRelationship(Graph *g, const char *name1, const char *name2, int score) {
    int index1 = -1, index2 = -1;
    for(int i = 0; i < g->num_characters; i++) {
        if(strcmp(g->characters[i].name, name1) == 0)
            index1 = i;
        if(strcmp(g->characters[i].name, name2) == 0)
            index2 = i;
    }

    if(index1 != -1 && index2 != -1) {
        g->characters[index1].relationship_score[index2] = score;
        g->characters[index2].relationship_score[index1] = score; // Undirected graph
    } else {
        printf("One or both characters not found!\n");
    }
}

// Function to print the graph
void printGraph(Graph *g) {
    printf("Romeo and Juliet's Love Connections:\n");
    for(int i = 0; i < g->num_characters; i++) {
        printf("%s: ", g->characters[i].name);
        for(int j = 0; j < g->num_characters; j++) {
            if(g->characters[i].relationship_score[j] != 0) {
                printf("(%s: %d) ", g->characters[j].name, g->characters[i].relationship_score[j]);
            }
        }
        printf("\n");
    }
}

// Function to free the graph
void freeGraph(Graph *g) {
    // No dynamic memory allocation hence nothing to free
}

int main() {
    Graph g;
    initializeGraph(&g);

    // Adding characters
    addCharacter(&g, "Romeo");
    addCharacter(&g, "Juliet");
    addCharacter(&g, "Mercutio");
    addCharacter(&g, "Tybalt");
    addCharacter(&g, "Benvolio");
    
    // Establishing relationships
    addRelationship(&g, "Romeo", "Juliet", 10);
    addRelationship(&g, "Romeo", "Mercutio", 7);
    addRelationship(&g, "Juliet", "Tybalt", -5);
    addRelationship(&g, "Benvolio", "Romeo", 8);
    addRelationship(&g, "Mercutio", "Benvolio", 6);
    
    // Print the graph
    printGraph(&g);
    
    // Freeing the graph resources
    freeGraph(&g);

    return 0;
}