//GPT-4o-mini DATASET v1.0 Category: Text to ASCII art generator ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_HEIGHT 10
#define MAX_WIDTH 100

// ASCII Art pattern for characters
const char * asciiArt[] = {
    "     ____   _       _\n",
    "    |  _ \\ | |     | |\n",
    "    | |_) || | ___ | |\n",
    "    |  _ < | |/ _ \\| |\n",
    "    | |_) || |  __/|_|\n",
    "    |____/ |_|\\___|(_)\n",
    "Kickstarting ASCII Art... Ready!\n"
};

// Function to get ASCII art for each character
void getASCIIGlyph(char c, char output[MAX_HEIGHT][MAX_WIDTH]) {
    if (c < 'A' || c > 'F') {
        // Fill with spaces for unsupported characters
        for (int i = 0; i < MAX_HEIGHT; i++)
            strcpy(output[i], "                                                                                ");
        return;
    }

    int index = c - 'A'; // Convert char to index
    const char *art = asciiArt[index];

    // Fill output with ASCII art
    char *line = strtok((char *)art, "\n");
    int i = 0;
    while (line && i < MAX_HEIGHT) {
        strcpy(output[i], line);
        line = strtok(NULL, "\n");
        i++;
    }

    // Fill rest with spaces if the art is shorter than MAX_HEIGHT
    for (; i < MAX_HEIGHT; i++) {
        strcpy(output[i], "                                                                                ");
    }
}

// Function to display the ASCII art from a text message
void displayASCIIArt(const char *message) {
    char output[MAX_HEIGHT][MAX_WIDTH];
    int len = strlen(message);
    
    // Iterate through each character in the input message
    for (int h = 0; h < MAX_HEIGHT; h++) {
        for (int i = 0; i < len; i++) {
            getASCIIGlyph(message[i], output);
            printf("%s", output[h]); // Print the h-th line of the ASCII representation
        }
        printf("\n"); // After printing all characters for this line, go to the next line
    }
}

// Main function to run the ASCII art generator
int main() {
    char input[100];

    printf("Welcome to the ASCII Art Generator!\n");
    printf("Please enter a string (A-F only): ");
    fgets(input, sizeof(input), stdin);
    input[strcspn(input, "\n")] = 0; // Remove trailing newline

    printf("\nYour ASCII Art Representation:\n\n");
    displayASCIIArt(input);
    
    // Exit message for better clarity
    printf("Thank you for using the ASCII Art Generator! Goodbye!\n");
    return 0;
}