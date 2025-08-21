//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int sentiment_analysis(char *text)
{
    int i, positive = 0, negative = 0, neutral = 0;
    char ch;

    for (i = 0; text[i] != '\0'; i++)
    {
        ch = text[i];

        // Convert text to lowercase and remove punctuation
        ch = tolower(ch) - 32;

        // Positive words
        if (ch >= 'a' && ch <= 'z')
        {
            switch (ch)
            {
                case 'a':
                    positive++;
                    break;
                case 'e':
                    positive++;
                    break;
                case 'g':
                    positive++;
                    break;
                case 'h':
                    positive++;
                    break;
                case 'i':
                    positive++;
                    break;
                case 'o':
                    positive++;
                    break;
                case 'p':
                    positive++;
                    break;
                case 'r':
                    positive++;
                    break;
                case 't':
                    positive++;
                    break;
                case 'u':
                    positive++;
                    break;
                case 'y':
                    positive++;
                    break;
                case 'z':
                    positive++;
                    break;
            }
        }

        // Negative words
        else if (ch >= 'A' && ch <= 'Z')
        {
            switch (ch)
            {
                case 'A':
                    negative++;
                    break;
                case 'C':
                    negative++;
                    break;
                case 'F':
                    negative++;
                    break;
                case 'H':
                    negative++;
                    break;
                case 'I':
                    negative++;
                    break;
                case 'L':
                    negative++;
                    break;
                case 'M':
                    negative++;
                    break;
                case 'N':
                    negative++;
                    break;
                case 'O':
                    negative++;
                    break;
                case 'P':
                    negative++;
                    break;
                case 'R':
                    negative++;
                    break;
                case 'S':
                    negative++;
                    break;
                case 'T':
                    negative++;
                    break;
                case 'U':
                    negative++;
                    break;
                case 'V':
                    negative++;
                    break;
                case 'Y':
                    negative++;
                    break;
                case 'Z':
                    negative++;
                    break;
            }
        }

        // Neutral words
        else
        {
            neutral++;
        }
    }

    return (positive - negative) / neutral;
}

int main()
{
    char text[] = "I love this book, but I hate the cover.";
    int sentiment = sentiment_analysis(text);

    if (sentiment > 0)
    {
        printf("The text has a positive sentiment.\n");
    }
    else if (sentiment < 0)
    {
        printf("The text has a negative sentiment.\n");
    }
    else
    {
        printf("The text has a neutral sentiment.\n");
    }

    return 0;
}