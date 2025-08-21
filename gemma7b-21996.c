//Gemma-7B DATASET v1.0 Category: Searching algorithm ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Create a hypothetical database of romantic poets
    struct poet
    {
        char name[20];
        int year_born;
        char genre[20];
    } poets[] =
    {
        {"William Shakespeare", 1564, "English"},
        {"John Keats", 1815, "English"},
        {"Robert Frost", 1874, "American"},
        {"Maya Angelou", 1928, "American"}
    };

    // Define a function to search for a poet by name
    int search_poet(char *name)
    {
        for (int i = 0; i < 4; i++)
        {
            if (strcmp(poets[i].name, name) == 0)
            {
                return i;
            }
        }

        return -1;
    }

    // Get the poet's name from the user
    char name[20];
    printf("Enter the poet's name: ");
    scanf("%s", name);

    // Search for the poet
    int poet_index = search_poet(name);

    // If the poet is found, print their information
    if (poet_index != -1)
    {
        printf("Name: %s\n", poets[poet_index].name);
        printf("Year of birth: %d\n", poets[poet_index].year_born);
        printf("Genre: %s\n", poets[poet_index].genre);
    }
    else
    {
        printf("No poet found.\n");
    }

    return 0;
}