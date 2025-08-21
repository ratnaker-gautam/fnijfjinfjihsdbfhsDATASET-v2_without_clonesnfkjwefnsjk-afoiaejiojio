//GEMINI-pro DATASET v1.0 Category: Spam Detection System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to check if a string contains any of the common spam keywords
int check_keywords(char *string)
{
    char *keywords[] = {"free", "money", "click", "win", "now", "urgent", "offer", "limited", "exclusive"};
    int num_keywords = sizeof(keywords) / sizeof(char *);

    for (int i = 0; i < num_keywords; i++)
    {
        if (strstr(string, keywords[i]) != NULL)
        {
            return 1;
        }
    }

    return 0;
}

// Function to check if a string contains any of the common spam phrases
int check_phrases(char *string)
{
    char *phrases[] = {"make money fast", "click here", "win a free", "limited time offer", "exclusive offer", "act now"};
    int num_phrases = sizeof(phrases) / sizeof(char *);

    for (int i = 0; i < num_phrases; i++)
    {
        if (strstr(string, phrases[i]) != NULL)
        {
            return 1;
        }
    }

    return 0;
}

// Function to check if a string contains any of the common spam email addresses
int check_email_addresses(char *string)
{
    char *email_addresses[] = {"@spam.com", "@freemail.com", "@noway.com", "@money.com", "@win.com"};
    int num_email_addresses = sizeof(email_addresses) / sizeof(char *);

    for (int i = 0; i < num_email_addresses; i++)
    {
        if (strstr(string, email_addresses[i]) != NULL)
        {
            return 1;
        }
    }

    return 0;
}

// Main function to test the spam detection system
int main()
{
    char *input_string = "Click here to win a free iPhone! Don't miss out on this limited time offer!";

    int keywords_found = check_keywords(input_string);
    int phrases_found = check_phrases(input_string);
    int email_addresses_found = check_email_addresses(input_string);

    if (keywords_found || phrases_found || email_addresses_found)
    {
        printf("The input string is likely spam.\n");
    }
    else
    {
        printf("The input string is not likely spam.\n");
    }

    return 0;
}