//Gemma-7B DATASET v1.0 Category: String manipulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <string.h>

int main()
{
    char str1[] = "The quick brown fox jumps over the lazy dog.";
    char str2[] = "A wise old owl sat on an old tree branch.";
    char str3[] = "The cat sat on the mat.";

    printf("Case: The Mysterious Letter\n");
    printf("--------------------\n");

    printf("Suspect 1: Mr. Fox\n");
    printf("Suspect 2: Mr. Owl\n");
    printf("Suspect 3: Mr. Cat\n");

    printf("---------------------------------------------------\n");

    // Compare str1 and str2
    if (strcmp(str1, str2) == 0)
    {
        printf("They are the same.\n");
    }
    else
    {
        printf("They are not the same.\n");
    }

    // Compare str2 and str3
    if (strcmp(str2, str3) == 0)
    {
        printf("They are the same.\n");
    }
    else
    {
        printf("They are not the same.\n");
    }

    printf("---------------------------------------------------\n");

    // Concatenate str1 and str2
    char str4[200];
    strcpy(str4, str1);
    strcat(str4, str2);

    printf("Suspect 4: Mr. Fox and Mr. Owl\n");
    printf("The combined string is: %s\n", str4);

    printf("---------------------------------------------------\n");

    return 0;
}