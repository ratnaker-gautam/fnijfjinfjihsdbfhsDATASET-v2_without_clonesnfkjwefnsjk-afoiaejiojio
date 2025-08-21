//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118 // Maximum number of elements in the periodic table
#define MAX_LENGTH 50 // Maximum length of an element name

typedef struct {
    char name[MAX_LENGTH]; // Element name
    int atomic_number; // Atomic number of the element
} Element;

Element periodic_table[MAX_ELEMENTS]; // The complete periodic table

// Function to initialize the periodic table
void init_periodic_table() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        periodic_table[i].atomic_number = -1; // Initialize atomic number to -1 (invalid)
    }
}

// Function to read the periodic table from a file
void read_periodic_table_from_file(char* filename) {
    FILE* file;
    char line[MAX_LENGTH];
    int i = 0;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_LENGTH, file)!= NULL) {
        if (i >= MAX_ELEMENTS) {
            printf("Error: Too many elements in file\n");
            exit(1);
        }
        sscanf(line, "%s %d", periodic_table[i].name, &periodic_table[i].atomic_number);
        i++;
    }

    fclose(file);
}

// Function to print the periodic table
void print_periodic_table() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (periodic_table[i].atomic_number!= -1) {
            printf("%-20s %d\n", periodic_table[i].name, periodic_table[i].atomic_number);
        }
    }
}

// Function to ask a question and check the answer
int ask_question(char* question, char* answer) {
    char input[MAX_LENGTH];
    printf("%s ", question);
    fgets(input, MAX_LENGTH, stdin);
    if (strcmp(input, answer) == 0) {
        return 1; // Correct answer
    } else {
        return 0; // Incorrect answer
    }
}

int main() {
    srand(time(NULL)); // Initialize random seed

    init_periodic_table();
    read_periodic_table_from_file("periodic_table.txt");

    int score = 0;
    int num_questions = 10;

    while (score < num_questions) {
        int index = rand() % MAX_ELEMENTS;
        if (periodic_table[index].atomic_number!= -1) {
            char question[MAX_LENGTH];
            sprintf(question, "What is the atomic number of %s? ", periodic_table[index].name);
            char answer[MAX_LENGTH];
            sprintf(answer, "%d", periodic_table[index].atomic_number);

            if (ask_question(question, answer)) {
                score++;
            }
        }
    }

    printf("You scored %d out of %d\n", score, num_questions);

    return 0;
}