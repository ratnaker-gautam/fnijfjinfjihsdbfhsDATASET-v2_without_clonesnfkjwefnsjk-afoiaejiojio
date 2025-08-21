//Gemma-7B DATASET v1.0 Category: Database simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {

    // Define a struct to store detective information
    typedef struct Detective {
        char name[20];
        int age;
        char occupation[20];
    } Detective;

    // Create a list of detectives
    Detective detectives[] = {
        {"Sherlock Holmes", 42, "Consulting Detective"},
        {"John Watson", 38, "Retired Army Captain"},
        {"Dr. Watson", 54, "Physicist"}
    };

    // Define a function to search for a detective
    int search_detective(char *name) {
        for (int i = 0; i < 3; i++) {
            if (strcmp(detectives[i].name, name) == 0) {
                return i;
            }
        }
        return -1;
    }

    // Get the detective's name from the user
    char detective_name[20];
    printf("Enter the detective's name: ");
    scanf("%s", detective_name);

    // Search for the detective
    int detective_index = search_detective(detective_name);

    // If the detective is found, print his information
    if (detective_index != -1) {
        printf("Detective: %s\n", detectives[detective_index].name);
        printf("Age: %d\n", detectives[detective_index].age);
        printf("Occupation: %s\n", detectives[detective_index].occupation);
    } else {
        // If the detective is not found, print an error message
        printf("Detective not found.\n");
    }

    return 0;
}