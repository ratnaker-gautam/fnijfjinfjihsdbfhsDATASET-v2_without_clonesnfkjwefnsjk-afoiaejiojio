//Falcon2-11B DATASET v1.0 Category: Spam Detection System ; Style: real-life
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include <regex.h>

int main()
{
    FILE *fp;
    char line[256];
    char email[256];
    char *words[256];
    char *email_words[256];
    regex_t regex;
    int i, j;

    // Read email from standard input
    if ((fp = fopen("-", "r")) == NULL)
    {
        fprintf(stderr, "Cannot open standard input\n");
        exit(1);
    }

    // Read email line by line and tokenize each line into words
    while (fgets(line, sizeof(line), fp)!= NULL)
    {
        char *token = strtok(line, " \t\n");
        while (token!= NULL)
        {
            strcpy(email, "");
            for (i = 0; i < strlen(token); i++)
            {
                if (isalpha(token[i]))
                    strcat(email, token[i]);
            }
            strcat(email, " ");
            words[i] = email;
        }
        i = 0;
    }
    fclose(fp);

    // Create regular expression for each spam word
    for (i = 0; i < 256; i++)
    {
        strcpy(email_words[i], words[i]);
        email_words[i][strlen(email_words[i]) - 1] = '\0';
        regexec(&regex, email_words[i], 0, NULL, 0);
        if (regexec(&regex, email_words[i], 0, NULL, 0) == 0)
        {
            printf("Spam detected in line %d: %s\n", i + 1, email_words[i]);
        }
    }
    return 0;
}