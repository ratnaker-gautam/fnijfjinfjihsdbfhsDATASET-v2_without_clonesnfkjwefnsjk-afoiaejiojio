//Falcon2-11B DATASET v1.0 Category: Typing Speed Test ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_WORD_LENGTH 10
#define NUM_WORDS 10
#define MAX_SENTENCE_LENGTH 30
#define NUM_SENTENCES 10

void testTypingSpeed(char *sentence[], int sentenceLength[], int words[]);

int main()
{
    char sentence[MAX_SENTENCE_LENGTH][MAX_WORD_LENGTH];
    int sentenceLength[NUM_SENTENCES];
    int words[NUM_SENTENCES];

    srand(time(0));

    for (int i = 0; i < NUM_SENTENCES; i++)
    {
        strcpy(sentence[i], "The quick brown fox jumps over the lazy dog.");
        sentenceLength[i] = strlen(sentence[i]);
        words[i] = rand() % sentenceLength[i];
    }

    testTypingSpeed(sentence, sentenceLength, words);

    return 0;
}

void testTypingSpeed(char *sentence[], int sentenceLength[], int words[])
{
    char input[MAX_WORD_LENGTH];
    int inputLength = 0;
    int correctWords = 0;
    int incorrectWords = 0;
    int totalWords = 0;
    int totalTime = 0;
    int sentenceIndex = 0;
    int wordIndex = 0;
    clock_t startTime, endTime;

    printf("Please type the following sentence: \n");
    for (int i = 0; i < NUM_SENTENCES; i++)
    {
        printf("%s\n", sentence[i]);
    }

    getchar(); // wait for enter key

    startTime = clock();

    while (1)
    {
        getchar(); // wait for enter key

        if (feof(stdin))
        {
            break;
        }

        if (inputLength == 0)
        {
            input[0] = getchar();
        }
        else
        {
            input[inputLength] = getchar();
        }

        if (input[inputLength - 1] == '\n')
        {
            input[inputLength - 1] = '\0';

            if (strcmp(input, sentence[sentenceIndex]) == 0)
            {
                correctWords++;
                totalWords++;
            }
            else
            {
                incorrectWords++;
            }

            inputLength = 0;
            wordIndex = words[sentenceIndex];

            if (wordIndex == sentenceLength[sentenceIndex])
            {
                sentenceIndex++;

                if (sentenceIndex == NUM_SENTENCES)
                {
                    break;
                }
            }
        }

        totalTime += clock() - startTime;
    }

    endTime = clock();

    printf("\nTyping speed: %f words per minute\n", (double)correctWords / (endTime - startTime) * 60);
    printf("Accuracy: %f%%\n", ((double)correctWords / (correctWords + incorrectWords)) * 100);

    printf("Sentence 1: %s\n", sentence[0]);
    printf("Sentence 2: %s\n", sentence[1]);
    printf("Sentence 3: %s\n", sentence[2]);
    printf("Sentence 4: %s\n", sentence[3]);
    printf("Sentence 5: %s\n", sentence[4]);
    printf("Sentence 6: %s\n", sentence[5]);
    printf("Sentence 7: %s\n", sentence[6]);
    printf("Sentence 8: %s\n", sentence[7]);
    printf("Sentence 9: %s\n", sentence[8]);
    printf("Sentence 10: %s\n", sentence[9]);
}