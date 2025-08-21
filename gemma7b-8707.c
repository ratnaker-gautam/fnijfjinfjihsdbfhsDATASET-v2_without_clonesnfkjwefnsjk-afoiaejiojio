//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: high level of detail
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <locale.h>

int main()
{
    setlocale(LC_ALL, "");
    char str[1000];
    printf("Enter a sentence: ");
    fgets(str, 1000, stdin);

    // Tokenize the sentence
    char *tokens[1000];
    int numTokens = tokenize(str, tokens);

    // Analyze the tokens
    for (int i = 0; i < numTokens; i++)
    {
        char *token = tokens[i];

        // Check if the token is a verb
        if (isVerb(token))
        {
            printf("Verb: %s\n", token);
        }

        // Check if the token is a noun
        else if (isNoun(token))
        {
            printf("Noun: %s\n", token);
        }

        // Check if the token is an adjective
        else if (isAdjective(token))
        {
            printf("Adjective: %s\n", token);
        }

        // Check if the token is a pronoun
        else if (isPronoun(token))
        {
            printf("Pronoun: %s\n", token);
        }

        // Check if the token is a determiner
        else if (isDeterminer(token))
        {
            printf("Determiner: %s\n", token);
        }
    }

    return 0;
}

int tokenize(char *str, char **tokens)
{
    int numTokens = 0;
    char *token = strtok(str, " ");

    while (token)
    {
        tokens[numTokens++] = token;
        token = strtok(NULL, " ");
    }

    return numTokens;
}

int isVerb(char *token)
{
    return isWordPart(token, "vb") || isWordPart(token, "vbn") || isWordPart(token, "vbz");
}

int isNoun(char *token)
{
    return isWordPart(token, "nn") || isWordPart(token, "ns") || isWordPart(token, "nns");
}

int isAdjective(char *token)
{
    return isWordPart(token, "adj") || isWordPart(token, "JJ") || isWordPart(token, "JJR") || isWordPart(token, "JJS");
}

int isPronoun(char *token)
{
    return isWordPart(token, "pron") || isWordPart(token, "PRP") || isWordPart(token, "PRP$") || isWordPart(token, "PossessivePronoun");
}

int isDeterminer(char *token)
{
    return isWordPart(token, "det") || isWordPart(token, "DT") || isWordPart(token, "THE") || isWordPart(token, "A") || isWordPart(token, "AN") || isWordPart(token, "THE");
}

int isWordPart(char *token, char *wordPart)
{
    return strstr(token, wordPart) != NULL;
}