//GPT-4o-mini DATASET v1.0 Category: Searching algorithm ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_LENGTH 50

// Struct for managing our mysterious list of artifacts
typedef struct {
    char name[ITEM_LENGTH];
    char description[ITEM_LENGTH];
} Artifact;

// Function prototypes
void generateArtifacts(Artifact artifacts[], int *count);
int binarySearch(Artifact artifacts[], int count, const char *query);
void displayArtifact(const Artifact *artifact);
void displayMenu();

int main() {
    Artifact artifacts[MAX_ITEMS];
    int count = 0;
    char query[ITEM_LENGTH];
    int choice, index;

    printf("Welcome to the Artifacts Archive!\n");
    
    // Generate a list of artifacts for our detective work
    generateArtifacts(artifacts, &count);

    do {
        displayMenu();
        scanf("%d", &choice);
        getchar(); // To consume the newline character after input
        
        switch (choice) {
        case 1:
            printf("Enter the name of the artifact you seek: ");
            fgets(query, ITEM_LENGTH, stdin);
            query[strcspn(query, "\n")] = '\0'; // Remove trailing newline

            // Perform a binary search in the sorted artifact list
            index = binarySearch(artifacts, count, query);
            if (index != -1) {
                displayArtifact(&artifacts[index]);
            } else {
                printf("Alas, the artifact named '%s' is not found in our records.\n", query);
            }
            break;
        case 2:
            printf("Exiting the Artifacts Archive. Until we meet again!\n");
            break;
        default:
            printf("That is not a valid option. Please try again.\n");
            break;
        }
    } while (choice != 2);

    return 0;
}

// Helper function to display the menu to the user
void displayMenu() {
    printf("Choose an option:\n");
    printf("1. Search for an artifact\n");
    printf("2. Exit\n");
    printf("Your choice: ");
}

// Generates some artifacts for search, like a true Sherlock Holmes catalog
void generateArtifacts(Artifact artifacts[], int *count) {
    strcpy(artifacts[(*count)++].name, "The Hound of the Baskervilles");
    strcpy(artifacts[(*count) - 1].description, "A chilling mystery involving a phantom dog.");
    
    strcpy(artifacts[(*count)++].name, "A Scandal in Bohemia");
    strcpy(artifacts[(*count) - 1].description, "Involves the clever Irene Adler.");
    
    strcpy(artifacts[(*count)++].name, "The Sign of the Four");
    strcpy(artifacts[(*count) - 1].description, "A tale of treasure, deception, and a four-person pact.");

    strcpy(artifacts[(*count)++].name, "The Adventure of the Speckled Band");
    strcpy(artifacts[(*count) - 1].description, "A mysterious death linked to a snake.");
    
    // Memorabilia sorted thusly for binary search
    qsort(artifacts, *count, sizeof(Artifact), (int(*)(const void*, const void*)) strcmp);
}

// Function to perform a binary search on the array of artifacts
int binarySearch(Artifact artifacts[], int count, const char *query) {
    int low = 0, high = count - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        // Compare the query against the mid artifact's name
        int cmp = strcmp(query, artifacts[mid].name);
        if (cmp == 0) {
            return mid; // Found
        }
        if (cmp < 0) {
            high = mid - 1; // Search in the left half
        } else {
            low = mid + 1; // Search in the right half
        }
    }

    return -1; // Not found
}

// Function to display the details of the found artifact
void displayArtifact(const Artifact *artifact) {
    printf("Artifact Found!\n");
    printf("Name: %s\n", artifact->name);
    printf("Description: %s\n", artifact->description);
}