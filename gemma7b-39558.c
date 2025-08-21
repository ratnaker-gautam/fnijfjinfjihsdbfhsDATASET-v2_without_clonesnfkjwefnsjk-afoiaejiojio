//Gemma-7B DATASET v1.0 Category: Text to ASCII art generator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_TEXT_LENGTH 255

int main()
{
    char text[MAX_TEXT_LENGTH];
    int text_length;

    // Get the text from the user
    printf("Enter text: ");
    fgets(text, MAX_TEXT_LENGTH, stdin);

    // Calculate the text length
    text_length = strlen(text);

    // Convert the text to ASCII art
    for (int i = 0; i < text_length; i++)
    {
        switch (text[i])
        {
            case 'a':
            case 'A':
                printf("  /\n"
                       " | \__)\n"
                       " \__) |\n");
                break;
            case 'b':
            case 'B':
                printf("    /\n"
                       " | \__)\n"
                       " \__) |\n"
                       " \__) |\n");
                break;
            case 'c':
            case 'C':
                printf("   /\n"
                       "  | \__)\n"
                       " \__) |\n"
                       " \__) |\n");
                break;
            case 'd':
            case 'D':
                printf("  /|/\n"
                       " | \__)\n"
                       " \__) |\n"
                       " \__) |\n");
                break;
            case 'e':
            case 'E':
                printf("  /|\n"
                       " | \__)\n"
                       " \__) |\n"
                       " \__) |\n");
                break;
            default:
                printf("Unknown character.\n");
                break;
        }
    }

    return 0;
}