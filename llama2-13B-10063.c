//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MIN_LENGTH 10
#define SPACE_CHAR ' '
#define HAPPY_CHAR '😊'
#define SMILEY_CHAR '😄'
#define THUMBS_UP_CHAR '👍'

void print_happy(void);
void print_smiley(void);
void print_thumbs_up(void);

int main(void) {
    srand(time(NULL));

    print_happy();
    print_smiley();
    print_thumbs_up();

    return 0;
}

void print_happy(void) {
    int length = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;
    char *message = malloc(length * sizeof(char));

    for (int i = 0; i < length; i++) {
        message[i] = HAPPY_CHAR;
    }

    printf("%s\n", message);
    free(message);
}

void print_smiley(void) {
    int length = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;
    char *message = malloc(length * sizeof(char));

    for (int i = 0; i < length; i++) {
        message[i] = SMILEY_CHAR;
    }

    printf("%s\n", message);
    free(message);
}

void print_thumbs_up(void) {
    int length = rand() % (MAX_LENGTH - MIN_LENGTH) + MIN_LENGTH;
    char *message = malloc(length * sizeof(char));

    for (int i = 0; i < length; i++) {
        message[i] = THUMBS_UP_CHAR;
    }

    printf("%s\n", message);
    free(message);
}