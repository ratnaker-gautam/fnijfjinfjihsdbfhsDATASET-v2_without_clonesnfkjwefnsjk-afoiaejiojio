//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

#define MAX_SUSPECTS 10
#define NAME_LENGTH 50

// Structure to represent a suspect
typedef struct {
    char name[NAME_LENGTH];
    int age;
    char occupation[NAME_LENGTH];
    char alibi[NAME_LENGTH];
} Suspect;

// Function to perform linear search through the list of suspects
int find_suspect(Suspect suspects[], int num_suspects, const char *name) {
    for (int i = 0; i < num_suspects; i++) {
        if (strcmp(suspects[i].name, name) == 0) {
            return i; // Found the suspect, return index
        }
    }
    return -1; // Suspect not found
}

// Function to display the suspect information
void display_suspect(Suspect *suspect) {
    printf("Name: %s\n", suspect->name);
    printf("Age: %d\n", suspect->age);
    printf("Occupation: %s\n", suspect->occupation);
    printf("Alibi: %s\n\n", suspect->alibi);
}

// Main function
int main() {
    // Set up the suspects
    Suspect suspects[MAX_SUSPECTS] = {
        {"John Smith", 34, "Butler", "I was serving dinner to the guests."},
        {"Mary Johnson", 29, "Lady", "I was in my room reading."},
        {"Thomas Brown", 48, "Gardener", "I was tending the roses."},
        {"Emily Davis", 40, "Cook", "I was preparing dessert."},
        {"Michael Wilson", 36, "Baker", "I was in the kitchen baking."},
        {"Sarah Taylor", 32, "Nanny", "I was attending to the children."},
        {"David Anderson", 55, "Detective", "I was investigating."},
        {"Linda Thomas", 45, "Housekeeper", "I was cleaning the living room."},
        {"James Martin", 50, "Footman", "I was serving drinks."},
        {"Anna Lee", 27, "Maid", "I was sorting the laundry."}
    };

    int num_suspects = 10; // Actual number of suspects
    
    // Introduction by Sherlock Holmes
    printf("Sherlock Holmes: Ah, Watson! It appears we have a list of suspects to investigate.\n");
    printf("Let us find out more about each suspect.\n\n");

    // Display all suspects for the detective work
    for (int i = 0; i < num_suspects; i++) {
        display_suspect(&suspects[i]);
    }

    // Prompt the user for a suspect's name to investigate
    char suspect_name[NAME_LENGTH];
    printf("Watson, please provide the name of the suspect you wish to investigate: ");
    fgets(suspect_name, NAME_LENGTH, stdin);
    suspect_name[strcspn(suspect_name, "\n")] = 0; // Remove newline character

    // Search for the suspect by name
    int result = find_suspect(suspects, num_suspects, suspect_name);

    // Provide feedback based on search results
    if (result != -1) {
        printf("Holmes: Ah, we have found the suspect '%s'. Here is what we know:\n", suspects[result].name);
        display_suspect(&suspects[result]);
    } else {
        printf("Holmes: Alas, Watson! The suspect '%s' is not among our list.\n", suspect_name);
    }

    return 0;
}