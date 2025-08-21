//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHAR 50
#define MAX_NODES 10

// Definition of a funny struct
typedef struct {
    char joke[MAX_CHAR];
    int punchline;
} JokeNode;

// Definition of a funny Linked List
typedef struct JokeList {
    JokeNode node;
    struct JokeList* next;
} JokeList;

// Function to create a new joke node
JokeList* createJokeNode(const char* joke, int punchline) {
    JokeList* newJoke = (JokeList*)malloc(sizeof(JokeList));
    if (!newJoke) {
        printf("Oops! Out of memory! It's a punchline disaster!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newJoke->node.joke, joke, MAX_CHAR);
    newJoke->node.punchline = punchline;
    newJoke->next = NULL;
    return newJoke;
}

// Function to add a joke to the list
void addJoke(JokeList** head, const char* joke, int punchline) {
    JokeList* newJoke = createJokeNode(joke, punchline);
    newJoke->next = *head;
    *head = newJoke;
}

// Function to display jokes
void displayJokes(JokeList* head) {
    JokeList* current = head;
    if (current == NULL) {
        printf("No jokes found! Are you serious? Laugh it out!\n");
        return;
    }
    while (current != NULL) {
        printf("Joke: %s | Punchline: %d\n", current->node.joke, current->node.punchline);
        current = current->next;
    }
}

// Function to free the joke list
void freeJokeList(JokeList* head) {
    JokeList* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

// Function to create a hilariously fun array of jokes
void createJokeArray(JokeNode jokeArray[MAX_NODES]) {
    strcpy(jokeArray[0].joke, "Why don't scientists trust atoms?");
    jokeArray[0].punchline = 1;

    strcpy(jokeArray[1].joke, "Because they make up everything!");
    jokeArray[1].punchline = 2;

    strcpy(jokeArray[2].joke, "I told my wife she was drawing her eyebrows too high.");
    jokeArray[2].punchline = 3;

    strcpy(jokeArray[3].joke, "She looked surprised!");
    jokeArray[3].punchline = 4;

    strcpy(jokeArray[4].joke, "What do you call fake spaghetti?");
    jokeArray[4].punchline = 5;

    strcpy(jokeArray[5].joke, "An impasta!");
    jokeArray[5].punchline = 6;

    strcpy(jokeArray[6].joke, "Why can't you give Elsa a balloon?");
    jokeArray[6].punchline = 7;

    strcpy(jokeArray[7].joke, "Because she will let it go!");
    jokeArray[7].punchline = 8;

    strcpy(jokeArray[8].joke, "What do you call a bear with no teeth?");
    jokeArray[8].punchline = 9;

    strcpy(jokeArray[9].joke, "A gummy bear!");
    jokeArray[9].punchline = 10;
}

// Main function to start the comedy show
int main() {
    JokeList* head = NULL;
    JokeNode jokeArray[MAX_NODES];
    
    // Creating array of jokes
    createJokeArray(jokeArray);
    
    printf("Welcome to the Jolly Jokes Show!\n");
    printf("We have a great lineup for you!\n\n");
    
    // Adding jokes to the linked list
    for (int i = 0; i < MAX_NODES; i += 2) {
        addJoke(&head, jokeArray[i].joke, jokeArray[i].punchline);
        addJoke(&head, jokeArray[i + 1].joke, jokeArray[i + 1].punchline);
    }
    
    // Displaying the jokes
    displayJokes(head);
    
    // Cleaning up
    printf("\nHope you had a good laugh! Cleaning up the stage...\n");
    freeJokeList(head);
    
    printf("Thank you for joining the Jolly Jokes Show! Come back anytime!\n");
    return 0;
}