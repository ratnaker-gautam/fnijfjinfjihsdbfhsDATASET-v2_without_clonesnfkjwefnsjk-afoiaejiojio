//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 10
#define MAX_SUBJECTS 5
#define MAX_ACTIONS 5
#define MAX_LOCATIONS 5
#define MAX_OBJECTS 5

typedef struct {
    char subject[30];
    char action[30];
    char location[30];
    char object[30];
} ConspiracyTheory;

void initialize_theories(ConspiracyTheory theories[MAX_THEORIES]) {
    const char *subjects[MAX_SUBJECTS] = {
        "Aliens", 
        "Governments", 
        "Big Pharma", 
        "5G Towers", 
        "Illuminati"
    };
    const char *actions[MAX_ACTIONS] = {
        "control", 
        "monitor", 
        "manipulate", 
        "distract", 
        "experiment on"
    };
    const char *locations[MAX_LOCATIONS] = {
        "Area 51", 
        "the moon", 
        "underwater bases", 
        "the White House", 
        "your neighborhood"
    };
    const char *objects[MAX_OBJECTS] = {
        "the weather", 
        "timelines", 
        "social media", 
        "food supply", 
        "world leaders"
    };

    for(int i = 0; i < MAX_THEORIES; i++) {
        strcpy(theories[i].subject, subjects[rand() % MAX_SUBJECTS]);
        strcpy(theories[i].action, actions[rand() % MAX_ACTIONS]);
        strcpy(theories[i].location, locations[rand() % MAX_LOCATIONS]);
        strcpy(theories[i].object, objects[rand() % MAX_OBJECTS]);
    }
}

void print_theory(ConspiracyTheory *theory) {
    printf("Conspiracy Theory: %s %s the %s with %s.\n", 
           theory->subject, 
           theory->action, 
           theory->location, 
           theory->object);
}

void generate_random_theory(ConspiracyTheory theories[MAX_THEORIES]) {
    int index = rand() % MAX_THEORIES;
    print_theory(&theories[index]);
}

int main() {
    srand(time(NULL));
    
    ConspiracyTheory theories[MAX_THEORIES];
    initialize_theories(theories);
    
    int choice;
    
    printf("Welcome to the Random Conspiracy Theory Generator!\n");

    while(1) {
        printf("Choose an option:\n");
        printf("1. Generate a new conspiracy theory\n");
        printf("2. Show all conspiracy theories\n");
        printf("3. Exit\n");
        printf("Your choice: ");
        
        scanf("%d", &choice);
        
        switch(choice) {
            case 1:
                generate_random_theory(theories);
                break;
            case 2:
                printf("Here are all the conspiracy theories:\n");
                for(int i = 0; i < MAX_THEORIES; i++) {
                    print_theory(&theories[i]);
                }
                break;
            case 3:
                printf("Exiting the generator. Stay curious!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
        printf("\n");
    }

    return 0;
}