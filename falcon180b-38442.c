//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_STR_LEN 1000
#define MAX_KEY_LEN 100

bool search(char *str, char *key)
{
    int i, j, k;
    bool found = false;

    // Check for empty string or key
    if (strlen(str) == 0 || strlen(key) == 0)
        return false;

    // Check for key in string
    i = 0;
    while (i < strlen(str))
    {
        j = 0;
        while (j < strlen(key) && str[i] == key[j])
        {
            i++;
            j++;
        }
        if (j == strlen(key))
        {
            found = true;
            break;
        }
        else
            i++;
    }

    return found;
}

int main()
{
    char str[MAX_STR_LEN], key[MAX_KEY_LEN];

    // Get string and key from user
    printf("Enter string to search in: ");
    fgets(str, MAX_STR_LEN, stdin);
    str[strcspn(str, "\n")] = '\0';
    printf("Enter key to search for: ");
    fgets(key, MAX_KEY_LEN, stdin);
    key[strcspn(key, "\n")] = '\0';

    // Search for key in string
    if (search(str, key))
        printf("Key found!\n");
    else
        printf("Key not found.\n");

    return 0;
}