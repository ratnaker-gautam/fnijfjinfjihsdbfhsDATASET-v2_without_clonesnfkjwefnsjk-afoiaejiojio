//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_WORDS 100
#define MAX_SENTENCES 10
#define MAX_CHARACTERS 1000

char words[MAX_WORDS][MAX_CHARACTERS];
int sentences[MAX_SENTENCES];
int numSentences = 0;

int main()
{
    srand(time(NULL));

    int i, j, k, l;
    int sentenceIndex = 0;

    char sentence[MAX_CHARACTERS];
    char word[MAX_CHARACTERS];
    char firstLetter[MAX_CHARACTERS];

    while (sentenceIndex < MAX_SENTENCES)
    {
        sentenceIndex++;

        printf("\nSentence %d:\n", sentenceIndex);

        for (i = 0; i < MAX_WORDS; i++)
        {
            words[i][0] = '\0';
        }

        for (i = 0; i < MAX_SENTENCES; i++)
        {
            sentences[i] = rand() % 2;
        }

        for (i = 0; i < MAX_SENTENCES; i++)
        {
            if (sentences[i] == 1)
            {
                for (j = 0; j < MAX_WORDS; j++)
                {
                    if (strcmp(words[j], "Sherlock") == 0)
                    {
                        words[j][0] = 'S';
                    }
                    else if (strcmp(words[j], "Holmes") == 0)
                    {
                        words[j][0] = 'H';
                    }
                    else if (strcmp(words[j], "Watson") == 0)
                    {
                        words[j][0] = 'W';
                    }
                }

                for (j = 0; j < MAX_WORDS; j++)
                {
                    for (k = 0; k < MAX_CHARACTERS; k++)
                    {
                        word[k] = words[j][k];
                    }
                    strcpy(sentence, word);
                    printf("%s ", sentence);
                    printf("\n");
                }

                firstLetter[0] = sentence[0];
                printf("The %c letter %c appeared %d times in the sentence.\n", sentence[0], firstLetter[0], sentence[0] - 'a' + 1);
                fflush(stdout);

                break;
            }
        }
    }

    return 0;
}