//GEMINI-pro DATASET v1.0 Category: Data structures visualization ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 30
#define MAX_SUSPECTS 10

// Sherlock's case file
typedef struct {
    char name[MAX_NAME];
    int age;
    char occupation[MAX_NAME];
    char motive[MAX_NAME];
} suspect_t;

// The suspects
suspect_t suspects[MAX_SUSPECTS] = {
    {"Watson", 35, "Doctor", "Jealousy"},
    {"Moriarty", 50, "Criminal mastermind", "Revenge"},
    {"Irene Adler", 28, "Opera singer", "Blackmail"},
    {"Inspector Lestrade", 42, "Police inspector", "Clumsiness"},
    {"Mycroft Holmes", 45, "Government official", "Family rivalry"},
    {"Charles Augustus Magnussen", 40, "Newspaper magnate", "Power"},
    {"The Red-Headed League", 33, "Gang of criminals", "Extortion"},
    {"The Boscombe Valley Mystery", 44, "Husband and wife", "Inheritance"},
    {"The Speckled Band", 25, "Stepfather and stepdaughter", "Murder"},
    {"The Sign of the Four", 30, "Indian treasure hunters", "Revenge"}
};

// Sherlock's map of connections
int connections[MAX_SUSPECTS][MAX_SUSPECTS];

// Helper function to print a suspect's details
void print_suspect(suspect_t *suspect) {
    printf("Name: %s\n", suspect->name);
    printf("Age: %d\n", suspect->age);
    printf("Occupation: %s\n", suspect->occupation);
    printf("Motive: %s\n\n", suspect->motive);
}

// Helper function to print the map of connections
void print_connections() {
    printf("Connections:\n");
    for (int i = 0; i < MAX_SUSPECTS; i++) {
        for (int j = 0; j < MAX_SUSPECTS; j++) {
            printf("%d ", connections[i][j]);
        }
        printf("\n");
    }
}

int main() {
    // Initialize the map of connections
    for (int i = 0; i < MAX_SUSPECTS; i++) {
        for (int j = 0; j < MAX_SUSPECTS; j++) {
            connections[i][j] = 0;
        }
    }

    // Add connections based on the case file
    connections[0][1] = 1; // Watson and Moriarty are connected
    connections[0][2] = 1; // Watson and Irene Adler are connected
    connections[0][3] = 1; // Watson and Inspector Lestrade are connected
    connections[1][4] = 1; // Moriarty and Mycroft Holmes are connected
    connections[1][5] = 1; // Moriarty and Charles Augustus Magnussen are connected
    connections[2][6] = 1; // Irene Adler and The Red-Headed League are connected
    connections[3][7] = 1; // Inspector Lestrade and The Boscombe Valley Mystery are connected
    connections[4][8] = 1; // Mycroft Holmes and The Speckled Band are connected
    connections[5][9] = 1; // Charles Augustus Magnussen and The Sign of the Four are connected

    // Print the suspects
    printf("Suspects:\n");
    for (int i = 0; i < MAX_SUSPECTS; i++) {
        print_suspect(&suspects[i]);
    }

    // Print the map of connections
    print_connections();

    // Sherlock's deductions
    printf("\nSherlock's deductions:\n");
    for (int i = 0; i < MAX_SUSPECTS; i++) {
        int connections_count = 0;
        for (int j = 0; j < MAX_SUSPECTS; j++) {
            connections_count += connections[i][j];
        }
        if (connections_count > 3) {
            printf("%s is a likely suspect.\n", suspects[i].name);
        }
    }

    return 0;
}