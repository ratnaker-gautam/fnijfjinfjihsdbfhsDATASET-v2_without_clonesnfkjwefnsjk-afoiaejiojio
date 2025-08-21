//GPT-4o-mini DATASET v1.0 Category: Linked list operations ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Clue {
    char description[256];
    struct Clue* next;
} Clue;

Clue* createClue(const char* description) {
    Clue* newClue = (Clue*)malloc(sizeof(Clue));
    if (!newClue) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    strncpy(newClue->description, description, 255);
    newClue->description[255] = '\0'; // Ensure null-termination
    newClue->next = NULL;
    return newClue;
}

void appendClue(Clue** head, const char* description) {
    Clue* newClue = createClue(description);
    if (*head == NULL) {
        *head = newClue;
        return;
    }
    Clue* last = *head;
    while (last->next != NULL) {
        last = last->next;
    }
    last->next = newClue;
}

void displayClues(const Clue* head) {
    if (head == NULL) {
        printf("There are no clues to investigate!\n");
        return;
    }
    printf("Clue List:\n");
    const Clue* temp = head;
    while (temp != NULL) {
        printf("- %s\n", temp->description);
        temp = temp->next;
    }
}

void freeClues(Clue* head) {
    Clue* temp;
    while (head != NULL) {
        temp = head;
        head = head->next;
        free(temp);
    }
}

void searchClue(const Clue* head, const char* keyword) {
    const Clue* temp = head;
    int found = 0;
    while (temp != NULL) {
        if (strstr(temp->description, keyword) != NULL) {
            printf("Found clue: %s\n", temp->description);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) {
        printf("No clues contain the keyword \"%s\".\n", keyword);
    }
}

int main() {
    Clue* head = NULL;
    char command[100];
    char description[256];
    
    printf("Welcome to the Holmes Query System!");
    printf("\nThe game is afoot! What would you like to do?\n");
    printf("Commands: append [description], display, search [keyword], quit\n");

    while (1) {
        printf("\nYour command: ");
        fgets(command, sizeof(command), stdin);
        
        // Remove newline character from command if present
        size_t command_len = strlen(command);
        if (command_len > 0 && command[command_len - 1] == '\n') {
            command[command_len - 1] = '\0';
        }

        if (strncmp(command, "append ", 7) == 0) {
            strcpy(description, command + 7);
            appendClue(&head, description);
            printf("Clue added: %s\n", description);
        } else if (strcmp(command, "display") == 0) {
            displayClues(head);
        } else if (strncmp(command, "search ", 7) == 0) {
            searchClue(head, command + 7);
        } else if (strcmp(command, "quit") == 0) {
            printf("Exiting the application. Remember, the game is never truly over!\n");
            break;
        } else {
            printf("Unknown command. Please try again!\n");
        }
    }

    freeClues(head);
    return 0;
}