//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: artistic
#include <stdio.h>
#include <string.h>

void spam_detector(char *message)
{
    int flags = 0;

    // Check for common spam words
    char *words[] = {"spam", "free", "lottery", "miracle"};
    for (int i = 0; i < 4; i++)
    {
        if (strstr(message, words[i]) != NULL)
        {
            flags++;
        }
    }

    // Check for unusual punctuation
    if (message[0] == '$' || message[0] == '%')
    {
        flags++;
    }

    // Check for excessive exclamation marks
    if (message[strlen(message) - 1] == '!')
    {
        flags++;
    }

    // Check for misleading subject lines
    if (strcmp(message, "Subject: Re: Re: Re:") == 0)
    {
        flags++;
    }

    // If the flag count is high, flag the message as spam
    if (flags > 3)
    {
        printf("Spam alert! Message: %s", message);
    }
}

int main()
{
    char message[] = "Subject: Free Gold! You Won't Believe What Happened Next!\n\nHi there, friend. Are you interested in learning more about the secret to making millions?\n\nClick here to find out: [spam link]\n";

    spam_detector(message);

    return 0;
}