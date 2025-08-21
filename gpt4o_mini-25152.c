//GPT-4o-mini DATASET v1.0 Category: Typing Speed Test ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_TEXT_LENGTH 600
#define MAX_BUFFER_SIZE 100

// Function declarations
void displayText(const char *text);
void startTypingTest(const char *text);
double calculateTimeTaken(clock_t start_time, clock_t end_time);
void generateRandomText(char *buffer, size_t size);
void printInstructions();

int main() {
    char randomText[MAX_TEXT_LENGTH];
    srand(time(NULL));  // Seed random number generator

    printInstructions();
    // Generate random text for the typing test
    generateRandomText(randomText, MAX_TEXT_LENGTH);

    printf("\nPress Enter to start the typing test...\n");
    getchar();

    startTypingTest(randomText);
    
    return 0;
}

void printInstructions() {
    printf("Typing Speed Test\n");
    printf("==================\n");
    printf("Instructions:\n");
    printf("1. You will see a text that you need to type as accurately as possible.\n");
    printf("2. Type the text you see and press Enter when you finish.\n");
    printf("3. Your typing speed will be calculated based on the time taken to type the text.\n\n");
}

void generateRandomText(char *buffer, size_t size) {
    // Simple example of generated text (you could expand this with a dictionary)
    const char *sampleText = "The quick brown fox jumps over the lazy dog. "
                             "This sentence contains every letter of the alphabet.";
                             
    // Copy sample text to buffer and fill the rest with random characters
    strncpy(buffer, sampleText, size);
    buffer[size - 1] = '\0';  // Null-terminate

    // Shuffle or add additional random characters to the end
    size_t len = strlen(buffer);
    for (size_t i = len; i < size - 1; i++) {
        buffer[i] = 'a' + rand() % 26;  // Add random lowercase letters
    }
    buffer[size - 1] = '\0';  // Null-terminate
}

void startTypingTest(const char *text) {
    char userInput[MAX_BUFFER_SIZE];
    clock_t startTime, endTime;

    printf("\nType the following text:\n");
    displayText(text);

    // Start time measurement
    startTime = clock();

    printf("\nYour input: ");
    fgets(userInput, sizeof(userInput), stdin);

    // Stop time measurement
    endTime = clock();

    // Calculate the time taken
    double timeTaken = calculateTimeTaken(startTime, endTime);
    
    // Check the accuracy
    int correctChars = 0;
    for (int i = 0; i < strlen(text) && i < strlen(userInput) - 1; i++) { // -1 to omit newline
        if (text[i] == userInput[i]) {
            correctChars++;
        }
    }

    int totalChars = strlen(text);
    double typingSpeed = (double)correctChars / timeTaken * 60;  // characters per minute

    printf("\nTyping Test Results:\n");
    printf("Total Characters: %d\n", totalChars);
    printf("Correct Characters: %d\n", correctChars);
    printf("Time Taken: %.2f seconds\n", timeTaken);
    printf("Typing Speed: %.2f characters per minute\n", typingSpeed);
}

void displayText(const char *text) {
    printf("%s\n", text);
}

double calculateTimeTaken(clock_t start_time, clock_t end_time) {
    return (double)(end_time - start_time) / CLOCKS_PER_SEC;
}