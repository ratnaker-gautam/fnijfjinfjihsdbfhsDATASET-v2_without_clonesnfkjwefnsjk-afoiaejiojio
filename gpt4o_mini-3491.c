//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Maximum size for user input and responses
#define MAX_INPUT_SIZE 256
#define MAX_RESPONSE_SIZE 512

// Sarcastic responses array
const char *sarcastic_responses[] = {
    "Oh wow, I'm absolutely on the edge of my seat!",
    "Please, tell me more. This is riveting stuff.",
    "How original! Is that all you've got?",
    "This is about as interesting as watching paint dry.",
    "Wow! Your brilliance is blinding!",
    "Oh sure, because that totally makes sense.",
    "Wow, I never would have guessed. Wait... yes, I did.",
    "You should seriously consider a career in comedy.",
    "I can hardly contain my excitement. NOT!",
    "Great story! I'm sure the whole world is waiting for the sequel."
};

// Function to generate a sarcastic response based on user input
void sarcastic_response(const char *input) {
    printf("You said: \"%s\"\n", input);
    int random_index = rand() % (sizeof(sarcastic_responses) / sizeof(sarcastic_responses[0]));
    printf("Sarcastic Response: %s\n", sarcastic_responses[random_index]);
}

// Main function to run the Sarcastic Response Generator
int main() {
    char user_input[MAX_INPUT_SIZE];
    
    printf("Welcome to the Sarcastic Response Generator!\n");
    printf("Type something below and hit enter for a sarcastic reply:\n");
    
    while (1) {
        printf("\nYou: ");
        fgets(user_input, sizeof(user_input), stdin);
        
        // Remove the newline character from the input
        user_input[strcspn(user_input, "\n")] = 0;

        // Check if the user wants to exit the program
        if (strcmp(user_input, "exit") == 0) {
            printf("Exiting... please don't let the door hit you on the way out!\n");
            break;
        } else if (strlen(user_input) == 0) {
            printf("Please, do us all a favor and say something real next time.\n");
            continue;
        }

        // Generate and display sarcastic response
        sarcastic_response(user_input);
    }
    
    return 0;
}