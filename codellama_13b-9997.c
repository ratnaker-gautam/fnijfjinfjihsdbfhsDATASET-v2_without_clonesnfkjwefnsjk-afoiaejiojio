//Code Llama-13B DATASET v1.0 Category: Spam Detection System ; Style: genius
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_MSG_LEN 1024
#define MAX_PHRASE_LEN 32
#define MAX_WORDS 10

typedef struct {
    char phrase[MAX_PHRASE_LEN];
    float score;
} Phrase;

void generate_phrases(Phrase phrases[], int num_phrases) {
    srand(time(NULL));
    for (int i = 0; i < num_phrases; i++) {
        phrases[i].score = (float)rand() / RAND_MAX;
        phrases[i].phrase[0] = (char)(65 + rand() % 26);
        phrases[i].phrase[1] = (char)(65 + rand() % 26);
        phrases[i].phrase[2] = (char)(65 + rand() % 26);
        phrases[i].phrase[3] = (char)(65 + rand() % 26);
        phrases[i].phrase[4] = (char)(65 + rand() % 26);
        phrases[i].phrase[5] = (char)(65 + rand() % 26);
        phrases[i].phrase[6] = (char)(65 + rand() % 26);
        phrases[i].phrase[7] = (char)(65 + rand() % 26);
        phrases[i].phrase[8] = (char)(65 + rand() % 26);
        phrases[i].phrase[9] = (char)(65 + rand() % 26);
        phrases[i].phrase[10] = (char)(65 + rand() % 26);
        phrases[i].phrase[11] = (char)(65 + rand() % 26);
        phrases[i].phrase[12] = (char)(65 + rand() % 26);
        phrases[i].phrase[13] = (char)(65 + rand() % 26);
        phrases[i].phrase[14] = (char)(65 + rand() % 26);
        phrases[i].phrase[15] = (char)(65 + rand() % 26);
        phrases[i].phrase[16] = (char)(65 + rand() % 26);
        phrases[i].phrase[17] = (char)(65 + rand() % 26);
        phrases[i].phrase[18] = (char)(65 + rand() % 26);
        phrases[i].phrase[19] = (char)(65 + rand() % 26);
        phrases[i].phrase[20] = (char)(65 + rand() % 26);
        phrases[i].phrase[21] = (char)(65 + rand() % 26);
        phrases[i].phrase[22] = (char)(65 + rand() % 26);
        phrases[i].phrase[23] = (char)(65 + rand() % 26);
        phrases[i].phrase[24] = (char)(65 + rand() % 26);
        phrases[i].phrase[25] = (char)(65 + rand() % 26);
        phrases[i].phrase[26] = (char)(65 + rand() % 26);
        phrases[i].phrase[27] = (char)(65 + rand() % 26);
        phrases[i].phrase[28] = (char)(65 + rand() % 26);
        phrases[i].phrase[29] = (char)(65 + rand() % 26);
        phrases[i].phrase[30] = (char)(65 + rand() % 26);
        phrases[i].phrase[31] = (char)(65 + rand() % 26);
        phrases[i].phrase[32] = (char)(65 + rand() % 26);
    }
}

void sort_phrases(Phrase phrases[], int num_phrases) {
    for (int i = 0; i < num_phrases; i++) {
        for (int j = i + 1; j < num_phrases; j++) {
            if (phrases[i].score < phrases[j].score) {
                Phrase temp = phrases[i];
                phrases[i] = phrases[j];
                phrases[j] = temp;
            }
        }
    }
}

int main() {
    Phrase phrases[MAX_WORDS];
    generate_phrases(phrases, MAX_WORDS);
    sort_phrases(phrases, MAX_WORDS);

    char msg[MAX_MSG_LEN];
    int msg_len;
    printf("Enter a message: ");
    fgets(msg, MAX_MSG_LEN, stdin);
    msg_len = strlen(msg);

    float score = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        if (msg_len >= phrases[i].score) {
            score += phrases[i].score;
        }
    }

    if (score > 0.5) {
        printf("Message is spam with score: %f\n", score);
    } else {
        printf("Message is not spam with score: %f\n", score);
    }

    return 0;
}