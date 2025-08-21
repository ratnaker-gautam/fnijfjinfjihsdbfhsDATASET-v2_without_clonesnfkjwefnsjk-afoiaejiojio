//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: thoughtful
#include <stdio.h>
#include <string.h>

int main()
{
    char str[1024];

    printf("Enter a message: ");
    fgets(str, 1024, stdin);

    // Detect spam using a combination of techniques
    int is_spam = detect_spam(str);

    if (is_spam)
    {
        printf("Message flagged as spam.\n");
    }
    else
    {
        printf("Message is not spam.\n");
    }

    return 0;
}

int detect_spam(char *str)
{
    // Analyze the text for common spam words
    char *spam_words[] = {"free", "lottery", "miracle", "spam"};
    int num_words = 4;

    for (int i = 0; i < num_words; i++)
    {
        if (strstr(str, spam_words[i]) != NULL)
        {
            return 1;
        }
    }

    // Check for excessive punctuation or capitalization
    if (punctuated_or_capitalized(str))
    {
        return 1;
    }

    // Analyze the sender's address
    if (suspicious_sender(str))
    {
        return 1;
    }

    // Return 0 if no spam indicators are found
    return 0;
}

int punctuated_or_capitalized(char *str)
{
    // Count the number of exclamation marks, question marks, and capital letters
    int num_punctuated = count_punctuated(str);
    int num_capitalized = count_capitalized(str);

    // If the number of punctuated or capitalized words exceeds a threshold, return 1
    if (num_punctuated > 3 || num_capitalized > 5)
    {
        return 1;
    }

    return 0;
}

int suspicious_sender(char *str)
{
    // Check if the sender's address is from a known spam domain
    char *spam_domains[] = {"gmail.com", "hotmail.com", "yahoo.com"};
    int num_domains = 3;

    for (int i = 0; i < num_domains; i++)
    {
        if (strstr(str, spam_domains[i]) != NULL)
        {
            return 1;
        }
    }

    return 0;
}

int count_punctuated(char *str)
{
    int count = 0;

    char *punctuators = "!.,?";

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (strchr(punctuators, str[i]) != NULL)
        {
            count++;
        }
    }

    return count;
}

int count_capitalized(char *str)
{
    int count = 0;

    for (int i = 0; str[i] != '\0'; i++)
    {
        if (str[i] >= 'A' && str[i] <= 'Z')
        {
            count++;
        }
    }

    return count;
}