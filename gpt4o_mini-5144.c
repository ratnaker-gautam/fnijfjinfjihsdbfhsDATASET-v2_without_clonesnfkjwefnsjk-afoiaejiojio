//GPT-4o-mini DATASET v1.0 Category: Random Conspiracy Theory Generator ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_THEORIES 100
#define MAX_STRENGTH 10

typedef struct {
    char subject[50];
    char action[100];
    char method[50];
    char result[150];
} Theory;

Theory theories[MAX_THEORIES];

void init_theories() {
    strcpy(theories[0].subject, "Aliens");
    strcpy(theories[0].action, "are monitoring");
    strcpy(theories[0].method, "using satellites disguised as stars");
    strcpy(theories[0].result, "to control our thoughts through radio waves.");
    
    strcpy(theories[1].subject, "The Illuminati");
    strcpy(theories[1].action, "are infiltrating");
    strcpy(theories[1].method, "by placing agents in the media");
    strcpy(theories[1].result, "to manipulate public opinion.");
    
    strcpy(theories[2].subject, "Bigfoot");
    strcpy(theories[2].action, "is actually");
    strcpy(theories[2].method, "an experiment conducted by government");
    strcpy(theories[2].result, "to test human reactions to unknown creatures.");
    
    strcpy(theories[3].subject, "Time Travelers");
    strcpy(theories[3].action, "are influencing");
    strcpy(theories[3].method, "by posing as historical figures");
    strcpy(theories[3].result, "to ensure the timeline remains stable.");
    
    strcpy(theories[4].subject, "COVID-19");
    strcpy(theories[4].action, "was developed");
    strcpy(theories[4].method, "in a lab hidden underground");
    strcpy(theories[4].result, "to decrease the world population.");
    
    // Add more theories for a total of MAX_THEORIES
    for (int i = 5; i < MAX_THEORIES; i++) {
        sprintf(theories[i].subject, "Unknown Subject %d", i);
        sprintf(theories[i].action, "is manipulating public perception through");
        sprintf(theories[i].method, "a secret society of%s", (i % 2 == 0) ? " AI" : " Artists");
        sprintf(theories[i].result, "to create a new world order focused on creativity.");
    }
}

void generate_random_theory() {
    srand(time(NULL));
    int index = rand() % MAX_THEORIES;
    
    printf("Conspiracy Theory #%d:\n", index + 1);
    printf("%s %s %s %s\n\n", 
           theories[index].subject, 
           theories[index].action, 
           theories[index].method, 
           theories[index].result);
}

void print_instructions() {
    printf("Welcome to the Random Conspiracy Theory Generator!\n");
    printf("Press Enter to generate a new conspiracy theory...\n");
    printf("Type 'exit' to quit the program.\n");
}

int main() {
    char input[10];
    init_theories();
    print_instructions();
    
    while (1) {
        fgets(input, sizeof(input), stdin);
        // Remove newline character from input
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            printf("Thank you for using the Random Conspiracy Theory Generator!\n");
            break;
        }
        
        generate_random_theory();
    }
    
    return 0;
}