//Code Llama-13B DATASET v1.0 Category: Haunted House Simulator ; Style: secure
// haunted_house.c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_GHOSTS 5
#define MAX_NAME_LEN 32
#define MAX_GHOST_BEHAVIOR 10

typedef struct {
    char name[MAX_NAME_LEN];
    char behavior[MAX_GHOST_BEHAVIOR];
} ghost_t;

ghost_t ghosts[NUM_GHOSTS] = {
    { "Billy", "flying" },
    { "Charlie", "crying" },
    { "Dora", "laughing" },
    { "Ellie", "spinning" },
    { "Frank", "screaming" },
};

void haunted_house(void) {
    int i, j;
    char input[100];
    char behavior[MAX_GHOST_BEHAVIOR];
    srand(time(NULL));

    printf("Welcome to the haunted house!\n");
    printf("You are about to enter a spooky and scary place.\n");
    printf("Please enter your name: ");
    fgets(input, 100, stdin);
    printf("You are entering the haunted house as %s\n", input);

    for (i = 0; i < NUM_GHOSTS; i++) {
        printf("Ghost %d: %s\n", i + 1, ghosts[i].name);
        printf("Ghost %d: %s\n", i + 1, ghosts[i].behavior);
    }

    printf("Enter a behavior for the ghosts: ");
    fgets(behavior, MAX_GHOST_BEHAVIOR, stdin);

    for (j = 0; j < NUM_GHOSTS; j++) {
        if (strcmp(ghosts[j].behavior, behavior) == 0) {
            printf("Ghost %d: %s\n", j + 1, ghosts[j].name);
            printf("Ghost %d: %s\n", j + 1, ghosts[j].behavior);
        }
    }
}

int main(void) {
    haunted_house();
    return 0;
}