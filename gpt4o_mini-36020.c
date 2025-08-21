//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to display the medieval scroll text
void displayScroll() {
    printf("Hear ye! Hear ye! Behold the ancient scroll:\n\n");
    printf("\"In the realm of code, where brave knights dwell,\n");
    printf("A scribe's swift fingers weave their tale so well.\n");
    printf("With care they strike each key, a noble quest,\n");
    printf("To capture thoughts divine and rise above the rest.\"\n\n");
}

// Function to get the current time in seconds
double currentTime() {
    return (double)clock() / CLOCKS_PER_SEC;
}

// Function to run the typing speed test
void typingSpeedTest() {
    char input[500];
    const char *scrollText = "In the realm of code, where brave knights dwell, "
                             "A scribe's swift fingers weave their tale so well. "
                             "With care they strike each key, a noble quest, "
                             "To capture thoughts divine and rise above the rest.";
    size_t len = strlen(scrollText);
    
    displayScroll();
    printf("Type the above text as quickly and accurately as possible:\n");

    double startTime = currentTime();
    
    // Get user input
    fgets(input, sizeof(input), stdin);
    double endTime = currentTime();

    // Calculate time taken
    double timeTaken = endTime - startTime;
    
    // Remove the newline character from input
    input[strcspn(input, "\n")] = 0; 

    // Calculate the speed and correctness
    int correctChars = 0;
    for (size_t i = 0; i < len && input[i] != '\0'; i++) {
        if (input[i] == scrollText[i]) {
            correctChars++;
        }
    }
    
    int totalCharsTyped = strlen(input);
    
    // Print the results
    printf("\n---- Result ----\n");
    printf("Time taken: %.2f seconds\n", timeTaken);
    printf("Total characters typed: %d\n", totalCharsTyped);
    printf("Correct characters: %d\n", correctChars);
    printf("Typing speed: %.2f characters per minute\n",
           (totalCharsTyped / timeTaken) * 60);
    
    if (correctChars == len) {
        printf("Thou hast transcribed the scroll flawlessly! Well done, noble scribe!\n");
    } else {
        printf("Alas! There were errors in thy transcription. Practice more, brave knight!\n");
    }
}

// Main function to guide the program
int main() {
    printf("Welcome, noble knight or fair scribe, to the Typing Speed Test!\n");
    printf("Prepare thyself to test thy skill in the art of transcription.\n");
    
    char choice;
    
    do {
        typingSpeedTest();
        
        printf("\nWould you like to take the test again? (Y/N): ");
        scanf(" %c", &choice);
        // Clear the input buffer
        while(getchar() != '\n');
    } while (choice == 'Y' || choice == 'y');
    
    printf("Farewell, brave soul! Until our paths cross again!\n");
    return 0;
}