//Falcon2-11B DATASET v1.0 Category: Text to ASCII art generator ; Style: mind-bending
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Function to generate ASCII art from a string
void generateASCIIArt(char* str) {
    // Convert the string to lowercase
    char* lowerStr = str;
    for (int i = 0; i < strlen(str); i++) {
        lowerStr[i] = tolower(lowerStr[i]);
    }
    
    // Generate the ASCII art
    printf("     ___    ___      ___\n");
    printf("    /   |  /   |    /   |\n");
    printf("   /  _  |  _  |   /  _  |\n");
    printf("  | |_| | |_| |  | |_| |\n");
    printf("  |  _  |  _  |  |  _  |\n");
    printf("  | |_| | |_| |  | |_| |\n");
    printf("  |___|  |___|  |___|\n");
    printf("\n");
    
    // Print the ASCII art
    printf("    _     __     _   _  _     __\n");
    printf("   | |   |  |   | | | || |   |  |\n");
    printf("   | |   |  |   | | | || |   |  |\n");
    printf("   | |   |  |   | | | || |   |  |\n");
    printf("   | |   |  |   | | | || |   |  |\n");
    printf("   |_|   |__|   | |_| || |___|  |\n");
    printf("             _  _       __\n");
    printf("            | || |     |  |\n");
    printf("            | || |     |  |\n");
    printf("            |_||_|     |__|\n");
    
    // Print the input string as ASCII art
    printf("      %s\n", lowerStr);
}

int main() {
    // Prompt the user for input
    printf("Enter a string: ");
    
    // Read the input string
    char str[100];
    fgets(str, sizeof(str), stdin);
    
    // Remove any trailing newline characters
    str[strcspn(str, "\n")] = '\0';
    
    // Generate the ASCII art
    generateASCIIArt(str);
    
    return 0;
}