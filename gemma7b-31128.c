//Gemma-7B DATASET v1.0 Category: Sentiment analysis tool ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SENTIMENT_WORDS 20

typedef struct SentimentWord
{
    char *word;
    int sentiment;
} SentimentWord;

SentimentWord words[MAX_SENTIMENT_WORDS];

void load_sentiment_words()
{
    words[0].word = "happy";
    words[0].sentiment = 1;

    words[1].word = "sad";
    words[1].sentiment = -1;

    words[2].word = "angry";
    words[2].sentiment = -2;

    words[3].word = "excited";
    words[3].sentiment = 2;

    words[4].word = "tired";
    words[4].sentiment = -3;

    words[5].word = "frustrated";
    words[5].sentiment = -4;

    words[6].word = "curious";
    words[6].sentiment = 3;

    words[7].word = "optimistic";
    words[7].sentiment = 4;

    words[8].word = "fearful";
    words[8].sentiment = -5;

    words[9].word = "joyful";
    words[9].sentiment = 5;

    words[10].word = "peaceful";
    words[10].sentiment = 6;

    words[11].word = "grateful";
    words[11].sentiment = 7;

    words[12].word = "inspired";
    words[12].sentiment = 8;

    words[13].word = "proud";
    words[13].sentiment = 9;

    words[14].word = "ashamed";
    words[14].sentiment = -6;

    words[15].word = "guilty";
    words[15].sentiment = -7;

    words[16].word = "desperate";
    words[16].sentiment = -8;

    words[17].word = "hateful";
    words[17].sentiment = -9;

    words[18].word = "malignant";
    words[18].sentiment = -10;

    words[19].word = "condemned";
    words[19].sentiment = -11;
}

int analyze_sentiment(char *sentence)
{
    load_sentiment_words();

    int sentiment = 0;
    char *word = strtok(sentence, " ");

    while (word)
    {
        for (int i = 0; i < MAX_SENTIMENT_WORDS; i++)
        {
            if (strcmp(word, words[i].word) == 0)
            {
                sentiment += words[i].sentiment;
            }
        }
        word = strtok(NULL, " ");
    }

    return sentiment;
}

int main()
{
    char sentence[] = "I am happy that I am alive.";
    int sentiment = analyze_sentiment(sentence);

    if (sentiment > 0)
    {
        printf("The sentiment of the sentence is positive.\n");
    }
    else if (sentiment < 0)
    {
        printf("The sentiment of the sentence is negative.\n");
    }
    else
    {
        printf("The sentiment of the sentence is neutral.\n");
    }

    return 0;
}