//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_FACTS 100
#define MAX_LENGTH 256

// Structure to hold a conspiracy theory
typedef struct {
    char theory[MAX_LENGTH];
    char facts[MAX_FACTS][MAX_LENGTH];
    int fact_count;
} ConspiracyTheory;

void initialize_theories(ConspiracyTheory theories[], int *count) {
    // Sample theories for initialization
    strcpy(theories[0].theory, "The Moon is a hologram created by aliens to keep humanity distracted.");
    theories[0].fact_count = 3;
    strcpy(theories[0].facts[0], "The moon landing was staged by major governments.");
    strcpy(theories[0].facts[1], "Astronauts reported strange visions while on the moon.");
    strcpy(theories[0].facts[2], "The moon constantly reflects sunlight in a way that suggests illusion.");
    
    strcpy(theories[1].theory, "Cats are extraterrestrial spies sent to monitor human behavior.");
    theories[1].fact_count = 4;
    strcpy(theories[1].facts[0], "Cats reportedly have advanced technology in their collars.");
    strcpy(theories[1].facts[1], "They exhibit behaviors resembling stealthy surveillance.");
    strcpy(theories[1].facts[2], "Some cats disappear for days, hinting at covert missions.");
    strcpy(theories[1].facts[3], "Their purring resembles a form of communication from outer space.");
    
    strcpy(theories[2].theory, "Birds are government drones used for mass surveillance.");
    theories[2].fact_count = 3;
    strcpy(theories[2].facts[0], "Birds rest on power lines to recharge their batteries.");
    strcpy(theories[2].facts[1], "Reports suggest that bird migration patterns are predictable.");
    strcpy(theories[2].facts[2], "Birdwatching has become a popular hobby among spies.");
    
    *count = 3; // Total number of theories initialized
}

void generate_theory(ConspiracyTheory theories[], int count) {
    srand(time(NULL));
    int index = rand() % count; // Randomly select a theory
    ConspiracyTheory selected_theory = theories[index];

    printf("CONSPIRACY THEORY:\n");
    printf("%s\n\n", selected_theory.theory);
    
    printf("Supporting Facts:\n");
    for (int i = 0; i < selected_theory.fact_count; i++) {
        printf("- %s\n", selected_theory.facts[i]);
    }
    
    printf("\nDiscuss the implications with friends, but remember... knowledge is power!\n\n");
}

void display_menu() {
    printf("Welcome to the Peaceful Conspiracy Theory Generator!\n");
    printf("1. Generate random conspiracy theory\n");
    printf("2. Exit\n");
    printf("Choose an option: ");
}

int main() {
    ConspiracyTheory theories[MAX_THEORIES];
    int theory_count;
    initialize_theories(theories, &theory_count);
    
    int choice;
    
    while (1) {
        display_menu();
        scanf("%d", &choice);

        if (choice == 1) {
            generate_theory(theories, theory_count);
        } else if (choice == 2) {
            printf("Thank you for using the Peaceful Conspiracy Theory Generator. Stay curious!\n");
            break;
        } else {
            printf("Invalid choice, please try again.\n");
        }
    }
    
    return 0;
}