//Falcon-180B DATASET v1.0 Category: Color Code Converter ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the color codes
#define BLACK 0
#define RED 1
#define GREEN 2
#define YELLOW 3
#define BLUE 4
#define MAGENTA 5
#define CYAN 6
#define WHITE 7

// Function to convert a color code to a string
void colorCodeToString(int colorCode, char* str) {
    switch(colorCode) {
        case BLACK:
            strcpy(str, "\033[30m");
            break;
        case RED:
            strcpy(str, "\033[31m");
            break;
        case GREEN:
            strcpy(str, "\033[32m");
            break;
        case YELLOW:
            strcpy(str, "\033[33m");
            break;
        case BLUE:
            strcpy(str, "\033[34m");
            break;
        case MAGENTA:
            strcpy(str, "\033[35m");
            break;
        case CYAN:
            strcpy(str, "\033[36m");
            break;
        case WHITE:
            strcpy(str, "\033[37m");
            break;
        default:
            strcpy(str, "");
            break;
    }
}

// Function to convert a string to a color code
int stringToColorCode(char* str) {
    if(strlen(str)!= 2)
        return -1;
    if(str[0]!= 27 || str[1] < 30 || str[1] > 37)
        return -1;
    return str[1] - 30;
}

// Main function
int main() {
    // Prompt the user for input
    char input[100];
    printf("Enter a string: ");
    fgets(input, 100, stdin);
    
    // Convert the string to a color code
    int colorCode = stringToColorCode(input);
    if(colorCode == -1) {
        printf("Invalid color code.\n");
        return 1;
    }
    
    // Convert the color code to a string
    char colorString[10];
    colorCodeToString(colorCode, colorString);
    
    // Print the color string
    printf("%s", colorString);
    
    // Print the original input
    printf("%s", input);
    
    return 0;
}