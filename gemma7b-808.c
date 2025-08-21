//Gemma-7B DATASET v1.0 Category: Spam Detection System ; Style: Linus Torvalds
#include <stdio.h>
#include <string.h>

#define MAX_SPAM_WORDS 100

char spam_words[MAX_SPAM_WORDS][20];

void load_spam_words(char *filename)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        return;
    }

    char line[200];
    int i = 0;
    while (fgets(line, 200, fp) != NULL)
    {
        strcpy(spam_words[i], line);
        i++;
    }

    fclose(fp);
}

int detect_spam(char *email)
{
    for (int i = 0; spam_words[i][0] != '\0'; i++)
    {
        if (strstr(email, spam_words[i]) != NULL)
        {
            return 1;
        }
    }

    return 0;
}

int main()
{
    load_spam_words("spam_words.txt");

    char email[] = "This email is spam!";

    if (detect_spam(email) == 1)
    {
        printf("Email is spam!\n");
    } else
    {
        printf("Email is not spam.\n");
    }

    return 0;
}