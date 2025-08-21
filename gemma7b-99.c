//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WORDS 100

int main()
{
    char **words = (char**)malloc(MAX_WORDS * sizeof(char*));
    char **spam_words = (char**)malloc(MAX_WORDS * sizeof(char*));

    // Load the spam words
    load_spam_words(spam_words);

    // Get the email text
    char email_text[1024];
    printf("Enter email text: ");
    fgets(email_text, 1024, stdin);

    // Tokenize the email text
    tokenize_email(words, email_text);

    // Check if the email text contains any spam words
    int is_spam = check_spam(words, spam_words);

    // Print the results
    if (is_spam)
    {
        printf("Spam detected!");
    }
    else
    {
        printf("No spam detected.");
    }

    free(words);
    free(spam_words);

    return 0;
}

void load_spam_words(char **spam_words)
{
    // Read the spam words from a file
    FILE *fp = fopen("spam_words.txt", "r");
    if (fp)
    {
        int i = 0;
        char line[1024];
        while (fgets(line, 1024, fp) != NULL)
        {
            spam_words[i] = strdup(line);
            i++;
        }
        fclose(fp);
    }
}

void tokenize_email(char **words, char *email_text)
{
    // Split the email text into words
    char *token = strtok(email_text, " ");
    while (token)
    {
        words[0] = strdup(token);
        token = strtok(NULL, " ");
        words++;
    }
}

int check_spam(char **words, char **spam_words)
{
    // Check if any of the words in the email text are spam words
    for (int i = 0; spam_words[i] != NULL; i++)
    {
        for (int j = 0; words[j] != NULL; j++)
        {
            if (strcmp(spam_words[i], words[j]) == 0)
            {
                return 1;
            }
        }
    }

    return 0;
}