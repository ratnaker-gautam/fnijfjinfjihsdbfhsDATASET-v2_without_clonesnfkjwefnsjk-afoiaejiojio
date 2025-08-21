//GEMINI-pro DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure of a case record
typedef struct {
    int case_id;
    char suspect_name[50];
    char crime_description[200];
    char evidence[100];
    int solved;
} case_record;

// Array of case records
case_record cases[100];

// Function to add a new case record
void add_case(int case_id, char *suspect_name, char *crime_description, char *evidence) {
    cases[case_id].case_id = case_id;
    strcpy(cases[case_id].suspect_name, suspect_name);
    strcpy(cases[case_id].crime_description, crime_description);
    strcpy(cases[case_id].evidence, evidence);
    cases[case_id].solved = 0;
}

// Function to print a case record
void print_case(int case_id) {
    printf("Case ID: %d\n", cases[case_id].case_id);
    printf("Suspect Name: %s\n", cases[case_id].suspect_name);
    printf("Crime Description: %s\n", cases[case_id].crime_description);
    printf("Evidence: %s\n", cases[case_id].evidence);
    printf("Solved: %d\n", cases[case_id].solved);
}

// Function to solve a case
void solve_case(int case_id) {
    cases[case_id].solved = 1;
}

// Function to print all unsolved cases
void print_unsolved_cases() {
    for (int i = 0; i < 100; i++) {
        if (!cases[i].solved) {
            print_case(i);
        }
    }
}

// Function to print all solved cases
void print_solved_cases() {
    for (int i = 0; i < 100; i++) {
        if (cases[i].solved) {
            print_case(i);
        }
    }
}

// Function to print all cases
void print_all_cases() {
    for (int i = 0; i < 100; i++) {
        print_case(i);
    }
}

// Main function
int main() {
    // Add some sample cases
    add_case(1, "John Smith", "Murder", "Bloody knife");
    add_case(2, "Jane Doe", "Theft", "Stolen jewelry");
    add_case(3, "Sherlock Holmes", "Fraud", "Forged documents");

    // Print all cases
    printf("All cases:\n");
    print_all_cases();

    // Print unsolved cases
    printf("Unsolved cases:\n");
    print_unsolved_cases();

    // Solve a case
    solve_case(1);

    // Print solved cases
    printf("Solved cases:\n");
    print_solved_cases();

    return 0;
}