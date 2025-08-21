//Gemma-7B DATASET v1.0 Category: Data mining ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    char **poem = NULL;
    int lines = 0;

    // Allocate memory for the poem
    poem = malloc(100 * sizeof(char *));
    for (int i = 0; i < 100; i++)
    {
        poem[i] = malloc(20 * sizeof(char));
    }

    // Read the poem from the file
    FILE *fp = fopen("poem.txt", "r");
    if (fp)
    {
        lines = readPoem(poem, fp);
    }

    // Analyze the poem
    analyzePoem(poem, lines);

    // Free the memory
    for (int i = 0; i < lines; i++)
    {
        free(poem[i]);
    }
    free(poem);

    return 0;
}

int readPoem(char **poem, FILE *fp)
{
    int lines = 0;
    char line[200];

    while (fgets(line, 200, fp) != NULL)
    {
        poem[lines] = strdup(line);
        lines++;
    }

    return lines;
}

void analyzePoem(char **poem, int lines)
{
    for (int i = 0; i < lines; i++)
    {
        // Analyze the line
        analyzeLine(poem[i]);
    }
}

void analyzeLine(char *line)
{
    // Count the number of words in the line
    int words = countWords(line);

    // Print the line
    printf("%s", line);

    // Print the number of words
    printf(" ( %d words )\n", words);
}

int countWords(char *line)
{
    int words = 0;
    char *word = strtok(line, " ");

    while (word)
    {
        words++;
        word = strtok(NULL, " ");
    }

    return words;
}