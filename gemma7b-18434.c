//Gemma-7B DATASET v1.0 Category: Text processing ; Style: active
#include <stdio.h>
#include <string.h>

int main()
{
    char text[] = "This is a text. It has many lines. Some lines may be long, while others are short. The text is full of interesting information.";

    // Step 1: Split the text into lines
    char **lines = NULL;
    int numLines = splitText(text, &lines);

    // Step 2: Analyze each line
    for (int i = 0; i < numLines; i++)
    {
        // Count the number of words in each line
        int numWords = countWords(lines[i]);

        // Print the line number and the number of words
        printf("Line %d: %d words\n", i + 1, numWords);
    }

    // Step 3: Free the allocated memory
    freeLines(lines);

    return 0;
}

int splitText(char *text, char **lines)
{
    char *ptr = text;
    int numLines = 0;

    while (ptr)
    {
        // Find the next line break
        char *nextLine = strstr(ptr, "\n");

        // Allocate memory for the line
        lines[numLines] = malloc(nextLine - ptr + 1);

        // Copy the line from the text
        memcpy(lines[numLines], ptr, nextLine - ptr);

        // Terminate the line with a null character
        lines[numLines][nextLine - ptr] = '\0';

        // Increment the number of lines
        numLines++;

        // Move the pointer to the next line
        ptr = nextLine + 1;
    }

    return numLines;
}

int countWords(char *line)
{
    char *word = strtok(line, " ");
    int numWords = 0;

    while (word)
    {
        numWords++;
        word = strtok(NULL, " ");
    }

    return numWords;
}

void freeLines(char **lines)
{
    for (int i = 0; lines[i] != NULL; i++)
    {
        free(lines[i]);
    }

    free(lines);
}