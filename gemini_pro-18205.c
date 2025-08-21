//GEMINI-pro DATASET v1.0 Category: String manipulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void main()
{
    char sentence[] = "This is a sample sentence.";
    int length = strlen(sentence);
    printf("The length of the sentence is: %d\n", length);

    char *newSentence = (char *)malloc(length + 1);
    strcpy(newSentence, sentence);
    printf("The copied sentence is: %s\n", newSentence);

    char *token = strtok(newSentence, " ");
    while (token != NULL)
    {
        printf("Token: %s\n", token);
        token = strtok(NULL, " ");
    }

    char *reversedSentence = (char *)malloc(length + 1);
    int i = 0;
    for (int j = length - 1; j >= 0; j--)
    {
        reversedSentence[i++] = sentence[j];
    }
    reversedSentence[i] = '\0';
    printf("The reversed sentence is: %s\n", reversedSentence);

    char *palindrome = (char *)malloc(length + 1);
    strcpy(palindrome, sentence);
    int isPalindrome = 1;
    for (int i = 0, j = length - 1; i < length / 2; i++, j--)
    {
        if (palindrome[i] != palindrome[j])
        {
            isPalindrome = 0;
            break;
        }
    }
    if (isPalindrome)
    {
        printf("The sentence is a palindrome.\n");
    }
    else
    {
        printf("The sentence is not a palindrome.\n");
    }

    free(newSentence);
    free(reversedSentence);
    free(palindrome);
}