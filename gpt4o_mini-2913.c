//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAX_INPUT_LENGTH 100
#define FORBIDDEN_CHAR '!' // The forbidden character of the realm

// Function to cleanse the input of forbidden letters
void purify_input(char *input) {
    // Array to hold purified input
    char purified[MAX_INPUT_LENGTH];
    int j = 0;

    // Traverse the original input
    for(int i = 0; i < strlen(input); i++) {
        if(input[i] != FORBIDDEN_CHAR) {
            purified[j++] = input[i]; // Add to purified input if not forbidden
        } else {
            printf("Beware! The character '%c' is forbidden in this realm!\n", FORBIDDEN_CHAR);
        }
    }
    purified[j] = '\0'; // Null terminate the purified string
    strcpy(input, purified); // Copy back the purified string
}

// Function to inquire the user for their name
void inquire_user() {
    char name[MAX_INPUT_LENGTH];

    // Introduction to the quest
    printf("Hail, noble user! What art thy name, valiant traveler? (Max %d characters)\n", MAX_INPUT_LENGTH-1);
    
    // Read user input
    fgets(name, sizeof(name), stdin);
    
    // Remove the newline character that fgets captures
    name[strcspn(name, "\n")] = 0;

    // Purify the input for forbidden characters
    purify_input(name);

    // Print the purified name
    printf("Thy name hath been accepted as: '%s'.\n", name);
}

// Function to test the sanctified name
void test_sanctification(const char *name) {
    // For testing purposes, we shall print the sanctified name, letting others know of the outcome.
    printf("In the annals of history, the name '%s' shall be recorded!\n", name);
}

int main() {
    // Declare a realm of characters for input
    inquire_user();

    // Example name used for testing sanctification (not necessary, just for demonstration)
    const char *name_to_test = "Sir Lancelot the Brave!";
    test_sanctification(name_to_test);
    
    // The quest concludes here
    printf("Thus, dear traveler, may thy journey be filled with glory and wisdom.\n");
    return 0;
}