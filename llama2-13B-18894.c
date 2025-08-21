//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define GRATITUDE_STRING "Gratitude is the memory of the heart."
#define MAX_LENGTH 1024

void printGratitude(void);
void printQuote(const char *quote);

int main(void)
{
    setbuf(stdin, NULL);
    setbuf(stdout, NULL);

    srand(time(NULL));

    printGratitude();

    printf(" press any key to continue...");
    getchar();

    return 0;
}

void printGratitude(void)
{
    char buffer[MAX_LENGTH];
    int i, j;

    for (i = 0; i < MAX_LENGTH; i++)
    {
        buffer[i] = ' ';
    }

    buffer[0] = 'G';
    buffer[1] = 'R';
    buffer[2] = 'A';
    buffer[3] = 'T';
    buffer[4] = 'I';
    buffer[5] = 'T';
    buffer[6] = 'U';
    buffer[7] = 'D';
    buffer[8] = 'E';

    for (j = 0; j < MAX_LENGTH; j++)
    {
        if (rand() % 2 == 0)
        {
            buffer[j] = '*';
        }
        else
        {
            buffer[j] = ' ';
        }
    }

    printQuote(buffer);
}

void printQuote(const char *quote)
{
    int i;

    for (i = 0; quote[i] != '\0'; i++)
    {
        putchar(quote[i]);
    }

    putchar('\n');
}