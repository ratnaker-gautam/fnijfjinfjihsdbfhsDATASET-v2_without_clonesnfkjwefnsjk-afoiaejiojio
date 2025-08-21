//LLAMA2-13B DATASET v1.0 Category: Game ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024
#define MILLISECONDS 1000

void happy(void);
void sad(void);

int main(void)
{
    srand(time(NULL));

    while (1) {
        happy();
        printf("Wheeeee! I'm so happy! \n");
        sleep(rand() % MILLISECONDS);
    }

    return 0;
}

void happy(void)
{
    int i, j;
    char str[MAX_LENGTH];

    for (i = 0; i < MAX_LENGTH; i++) {
        str[i] = 'H';
    }

    for (j = 0; j < MAX_LENGTH; j++) {
        if (rand() % 2) {
            str[j] = 'e';
        } else {
            str[j] = 'E';
        }
    }

    printf("Happiness is: %s\n", str);
}

void sad(void)
{
    int i, j;
    char str[MAX_LENGTH];

    for (i = 0; i < MAX_LENGTH; i++) {
        str[i] = 'S';
    }

    for (j = 0; j < MAX_LENGTH; j++) {
        if (rand() % 2) {
            str[j] = 'a';
        } else {
            str[j] = 'A';
        }
    }

    printf("Sadness is: %s\n", str);
}