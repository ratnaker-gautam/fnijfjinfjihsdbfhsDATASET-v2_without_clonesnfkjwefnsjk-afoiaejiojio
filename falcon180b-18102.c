//Falcon-180B DATASET v1.0 Category: Typing Speed Test ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>

#define MAX_WORDS 100
#define WORD_LENGTH_MIN 4
#define WORD_LENGTH_MAX 10

char *words[MAX_WORDS];
int num_words;

void load_words(void)
{
    FILE *file;
    char line[100];
    char word[100];
    int i = 0;

    file = fopen("words.txt", "r");
    if (file == NULL)
    {
        printf("Error: Could not open words.txt\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), file)!= NULL)
    {
        if (strlen(line) >= WORD_LENGTH_MIN && strlen(line) <= WORD_LENGTH_MAX)
        {
            strcpy(word, line);
            words[i] = word;
            i++;
        }
    }

    num_words = i;
    fclose(file);
}

void shuffle_words(void)
{
    int i, j;
    for (i = 0; i < num_words - 1; i++)
    {
        j = rand() % num_words;
        char *temp = words[i];
        words[i] = words[j];
        words[j] = temp;
    }
}

int main(void)
{
    srand(time(NULL));
    load_words();
    shuffle_words();

    int score = 0;
    int correct_words = 0;
    int total_words = num_words;

    printf("Welcome to the Romeo and Juliet Typing Speed Test!\n");
    printf("You will be typing lines from the famous play.\n");
    printf("Press enter to begin...\n");
    fflush(stdin);
    getchar();

    for (int i = 0; i < num_words; i++)
    {
        printf("%s", words[i]);
        fflush(stdout);
        char input[100];
        fgets(input, sizeof(input), stdin);
        if (strcmp(input, words[i]) == 0)
        {
            score++;
            correct_words++;
        }
    }

    printf("\n\nTest complete!\n");
    printf("You scored %d out of %d.\n", score, total_words);
    printf("Your accuracy is %.2f%%\n", (float)correct_words / total_words * 100);

    return 0;
}