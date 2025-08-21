//LLAMA2-13B DATASET v1.0 Category: Text processing ; Style: cheerful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Define the cheerful text colors
#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
#define BRIGHT_BLUE   "\033[94m"
#define BRIGHT_PURPLE "\033[95m"

// Define the program name and version
#define PROGRAM_NAME "HappyTextProcessor"
#define VERSION "1.0.0"

// Define the happy text processing functions
void happy_text_processor(char *text);
void add_bright_color(char *text, char color);
void add_smiley(char *text, char smiley);

int main(void)
{
    // Welcome message
    printf(BRIGHT_GREEN "Welcome to HappyTextProcessor %s!%s\n", VERSION, BRIGHT_YELLOW);

    // Ask user for input text
    printf(BRIGHT_PURPLE "Enter some text to process: ");
    char text[100];
    fgets(text, 100, stdin);

    // Process the text with happy text functions
    happy_text_processor(text);

    // Bye message
    printf(BRIGHT_BLUE "Bye for now!%s\n", BRIGHT_YELLOW);

    return 0;
}

// Happy text processing functions
void happy_text_processor(char *text)
{
    // Add bright colors to the text
    add_bright_color(text, BRIGHT_GREEN);
    add_bright_color(text, BRIGHT_YELLOW);
    add_bright_color(text, BRIGHT_BLUE);
    add_bright_color(text, BRIGHT_PURPLE);

    // Add smiley faces to the text
    add_smiley(text, ":D");
    add_smiley(text, ":P");
    add_smiley(text, ":O");
    add_smiley(text, ":-)");

    // Print the processed text
    printf(text);
}

void add_bright_color(char *text, char color)
{
    // Loop through each character in the text
    for (int i = 0; text[i] != '\0'; i++)
    {
        // If the character is a letter or digit, add the bright color
        if (isalnum(text[i]))
        {
            text[i] = color;
        }
    }
}

void add_smiley(char *text, char smiley)
{
    // Loop through each character in the text
    for (int i = 0; text[i] != '\0'; i++)
    {
        // If the character is a letter or digit, add the smiley face
        if (isalnum(text[i]))
        {
            text[i] = smiley;
        }
    }
}