//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

#define MAX_WORDS 100
#define MAX_WORD_LENGTH 20

char words[MAX_WORDS][MAX_WORD_LENGTH];
int num_words;

void load_words(char *filename)
{
    FILE *fp;
    char line[80];
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL)
    {
        fprintf(stderr, "Error: could not open file '%s'\n", filename);
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL)
    {
        line[strcspn(line, "\n")] = '\0';
        strcpy(words[i], line);
        i++;
    }

    num_words = i;
    fclose(fp);
}

int main()
{
    char word[MAX_WORD_LENGTH];
    int i, j, correct = 0, wrong = 0, total = 0;
    double speed = 0.0, accuracy = 0.0;
    clock_t start, end;

    printf("Welcome to the Typing Speed Test!\n");

    load_words("words.txt");

    printf("Loading words... done.\n");

    printf("Enter your name: ");
    scanf("%s", word);

    printf("Hello, %s! Let's start the test.\n", word);

    start = clock();
    for (i = 0; i < num_words; i++)
    {
        printf("Word #%d: ", i+1);
        fflush(stdout);
        fgets(word, sizeof(word), stdin);
        word[strcspn(word, "\n")] = '\0';

        if (strcmp(word, words[i]) == 0)
        {
            correct++;
        }
        else
        {
            wrong++;
        }

        total++;
    }

    end = clock();
    speed = (double)total / (double)(end - start);
    accuracy = (double)correct / (double)total;

    printf("\nTest results:\n");
    printf("Words per minute: %.2f\n", speed);
    printf("Accuracy: %.2f%%\n", accuracy * 100.0);

    return 0;
}