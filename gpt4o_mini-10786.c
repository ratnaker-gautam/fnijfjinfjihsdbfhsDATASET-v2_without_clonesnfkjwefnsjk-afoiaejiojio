//GPT-4o-mini DATASET v1.0 Category: Syntax parsing ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_VILLAGERS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
    bool isKnight; // true if the villager is a knight
} Villager;

void displayVillagers(Villager villagers[], int count);
void addVillager(Villager villagers[], int *count, const char *name, int age, bool isKnight);
bool parseInput(char *input, char *name, int *age, bool *isKnight);

int main() {
    Villager villagers[MAX_VILLAGERS];
    int count = 0;
    char input[100];
    
    printf("Welcome to the Kingdom of Clandestine!\n");
    printf("Enter villagers' information (Name Age IsKnight). Type 'exit' to leave:\n");

    // The Grand Loop
    while (true) {
        printf("> ");
        fgets(input, sizeof(input), stdin);
        
        // Check for exit command
        if (strcmp(input, "exit\n") == 0) {
            printf("Farewell, noble player!\n");
            break;
        }

        char name[MAX_NAME_LENGTH];
        int age;
        bool isKnight;
        
        // Parsing the input of names, ages and knighthood
        if (parseInput(input, name, &age, &isKnight)) {
            addVillager(villagers, &count, name, age, isKnight);
            displayVillagers(villagers, count);
        } else {
            printf("Alas! The input does not match the required format. Please try again.\n");
        }
    }

    return 0;
}

// Function to display the list of villagers
void displayVillagers(Villager villagers[], int count) {
    printf("List of Villagers:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Age: %d, %s\n", villagers[i].name, villagers[i].age, 
               villagers[i].isKnight ? "Knight" : "Peasant");
    }
}

// Function to add a new villager to the list
void addVillager(Villager villagers[], int *count, const char *name, int age, bool isKnight) {
    if (*count < MAX_VILLAGERS) {
        strcpy(villagers[*count].name, name);
        villagers[*count].age = age;
        villagers[*count].isKnight = isKnight;
        (*count)++;
    } else {
        printf("The village of Clandestine is full! Cannot add more villagers.\n");
    }
}

// Function to parse the input string and extract villager details
bool parseInput(char *input, char *name, int *age, bool *isKnight) {
    // Initialize parameters
    *isKnight = false;
    
    // Tokenize the input
    char *token = strtok(input, " ");
    if (token != NULL) {
        strcpy(name, token);
    } else {
        return false; // No name found
    }

    token = strtok(NULL, " ");
    if (token != NULL) {
        *age = atoi(token);
    } else {
        return false; // No age found
    }

    token = strtok(NULL, " ");
    if (token != NULL) {
        if (strcmp(token, "1") == 0) {
            *isKnight = true; // Knight
        } else if (strcmp(token, "0") == 0) {
            *isKnight = false; // Peasant
        } else {
            return false; // Invalid isKnight input
        }
    } else {
        return false; // No isKnight status found
    }
    
    return true; // Successfully parsed input
}