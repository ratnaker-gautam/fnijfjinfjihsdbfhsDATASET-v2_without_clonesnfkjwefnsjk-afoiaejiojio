//Falcon-180B DATASET v1.0 Category: Text to Morse code conversion ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_LINE_LENGTH 80

char *morse_table[] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---", "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-", "..-", "...-", ".--", "-..-", "-.--", "--..", "-----", ".----", "..---", "...--", "....-", ".....", "-....", "--...", "---..", "----.", "-----", "----"
};

void *morse_thread(void *arg) {
    char *line = arg;
    char *word = strtok(line, " ");
    while (word!= NULL) {
        int i;
        for (i = 0; i < strlen(word); i++) {
            if (isalpha(word[i])) {
                printf("%s ", morse_table[(int) toupper(word[i]) - 65]);
            } else {
                printf("%s ", word);
            }
        }
        printf("\n");
        word = strtok(NULL, " ");
    }
    return NULL;
}

int main() {
    char input[MAX_LINE_LENGTH];
    printf("Enter text to convert to Morse code:\n");
    fgets(input, MAX_LINE_LENGTH, stdin);
    pthread_t threads[MAX_THREADS];
    int count = 0;
    char *token = strtok(input, "\n");
    while (token!= NULL) {
        if (count >= MAX_THREADS) {
            printf("Maximum number of threads reached.\n");
            break;
        }
        pthread_create(&threads[count], NULL, morse_thread, token);
        count++;
        token = strtok(NULL, "\n");
    }
    for (int i = 0; i < count; i++) {
        pthread_join(threads[i], NULL);
    }
    return 0;
}