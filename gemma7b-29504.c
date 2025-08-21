//Gemma-7B DATASET v1.0 Category: Spell checking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <rpc/rpc.h>

char **spell_check(char *word)
{
    char **dictionary = (char **)malloc(100 * sizeof(char *));
    for (int i = 0; i < 100; i++)
    {
        dictionary[i] = (char *)malloc(20 * sizeof(char));
    }

    FILE *fp = fopen("dictionary.txt", "r");
    char line[200];
    int i = 0;
    while (fgets(line, 200, fp) != NULL)
    {
        dictionary[i++] = strdup(line);
    }

    fclose(fp);

    if (strcmp(word, dictionary[0]) == 0)
    {
        return dictionary[0];
    }

    for (int j = 1; dictionary[j] != NULL; j++)
    {
        if (strcmp(word, dictionary[j]) == 0)
        {
            return dictionary[j];
        }
    }

    return NULL;
}

int main()
{
    char *word = "hello";
    char **result = spell_check(word);

    if (result != NULL)
    {
        printf("Word: %s, Found: %s\n", word, result);
    }
    else
    {
        printf("Word: %s, Not Found\n", word);
    }

    return 0;
}