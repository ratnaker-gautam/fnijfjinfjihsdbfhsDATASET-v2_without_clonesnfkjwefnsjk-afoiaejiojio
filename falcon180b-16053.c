//Falcon-180B DATASET v1.0 Category: Alien Language Translator ; Style: multi-threaded
#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<string.h>
#include<ctype.h>

#define MAX 100

char input[MAX];
char output[MAX];

int count = 0;

void *translator(void *arg) {
    char *english_word = arg;
    char *alien_word;
    int i, j;

    for(i = 0, j = strlen(english_word) - 1; i < j; i++, j--) {
        alien_word = malloc(j - i + 1);
        strncpy(alien_word, english_word + i, j - i);
        alien_word[j - i] = '\0';

        printf("Thread %d is translating %s to alien language\n", count++, alien_word);
        sleep(1);

        strcat(output, alien_word);
        free(alien_word);
    }

    pthread_exit(0);
}

int main() {
    pthread_t thread_id[10];
    char *token;
    int i;

    printf("Enter a sentence in English: ");
    fgets(input, MAX, stdin);

    token = strtok(input, " ");

    while(token!= NULL) {
        pthread_create(&thread_id[count], NULL, translator, token);
        count++;
        token = strtok(NULL, " ");
    }

    for(i = 0; i < count; i++) {
        pthread_join(thread_id[i], NULL);
    }

    printf("\nThe translated sentence in alien language is: %s\n", output);

    return 0;
}