//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118 // Number of elements in the periodic table
#define MAX_NAME_LENGTH 20 // Maximum length of an element's name
#define MAX_SYMBOL_LENGTH 3 // Maximum length of an element's symbol
#define MAX_ATOMIC_NUMBER_LENGTH 4 // Maximum length of an element's atomic number

// Struct to hold element information
typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
} Element;

// Function to initialize the periodic table
void init_periodic_table(Element* table) {
    int i;
    
    for (i = 0; i < NUM_ELEMENTS; i++) {
        table[i].name[0] = '\0';
        table[i].symbol[0] = '\0';
        table[i].atomic_number = 0;
    }
}

// Function to generate a random element from the periodic table
Element* get_random_element(Element* table) {
    int index;
    
    srand(time(NULL));
    index = rand() % NUM_ELEMENTS;
    
    return &table[index];
}

// Function to print an element's information
void print_element(Element* element) {
    printf("Name: %s\n", element->name);
    printf("Symbol: %s\n", element->symbol);
    printf("Atomic Number: %d\n\n", element->atomic_number);
}

// Function to prompt the user for an element name, symbol, or atomic number
Element* prompt_for_element(Element* table) {
    char input[MAX_NAME_LENGTH];
    Element* element;
    
    printf("Enter an element name, symbol, or atomic number:\n");
    scanf("%s", input);
    
    element = get_random_element(table);
    while (strcmp(element->name, input) && strcmp(element->symbol, input) && element->atomic_number!= atoi(input)) {
        element = get_random_element(table);
    }
    
    return element;
}

int main() {
    Element periodic_table[NUM_ELEMENTS];
    int correct_answers = 0;
    int total_questions = 0;
    int i;
    
    init_periodic_table(periodic_table);
    
    while (1) {
        Element* element = prompt_for_element(periodic_table);
        print_element(element);
        
        printf("Is this correct? (y/n)\n");
        char answer;
        scanf(" %c", &answer);
        
        if (answer == 'y' || answer == 'Y') {
            correct_answers++;
        }
        
        total_questions++;
        if (total_questions == 10) {
            break;
        }
    }
    
    printf("You got %d out of %d correct.\n", correct_answers, total_questions);
    
    return 0;
}