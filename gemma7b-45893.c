//Gemma-7B DATASET v1.0 Category: String manipulation ; Style: unmistakable
#include <stdio.h>
#include <string.h>

int main()
{
    char str[] = "Hello, world!";
    char *p = str;
    char *q = str;
    int i = 0;

    printf("Original string: %s\n", str);

    // Find the first occurrence of the letter 'o'
    p = strstr(str, "o");

    // If 'o' is found, replace it with 'a'
    if (p)
    {
        *p = 'a';
    }

    // Print the modified string
    printf("Modified string: %s\n", str);

    // Count the number of vowels in the string
    i = countVowels(str);

    // Print the number of vowels
    printf("Number of vowels: %d\n", i);

    return 0;
}

int countVowels(char *str)
{
    int i = 0;
    int count = 0;

    while (str[i] != '\0')
    {
        if (str[i] == 'a' || str[i] == 'e' || str[i] == 'i' || str[i] == 'o' || str[i] == 'u')
        {
            count++;
        }

        i++;
    }

    return count;
}