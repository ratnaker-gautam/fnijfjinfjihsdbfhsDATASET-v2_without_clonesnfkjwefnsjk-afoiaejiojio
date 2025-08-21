//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LENGTH 1024

void dreamcatcher(void) {
    char dream[MAX_LENGTH];
    int dream_len;

    // Ask the user to enter their dream
    printf("What's your dream? \n");
    fgets(dream, MAX_LENGTH, stdin);

    // Check if the dream is too long
    dream_len = strlen(dream);
    if (dream_len > MAX_LENGTH) {
        printf("Dream too long! Try again... \n");
        dreamcatcher();
        return;
    }

    // Check if the dream is empty
    if (dream_len == 0) {
        printf("No dream entered! Try again... \n");
        dreamcatcher();
        return;
    }

    // Check if the dream contains any invalid characters
    for (int i = 0; i < dream_len; i++) {
        if (!isalnum(dream[i])) {
            printf("Invalid character found! Try again... \n");
            dreamcatcher();
            return;
        }
    }

    // If everything is good, print a success message
    printf("Dream successfully caught! \n");
}

int main() {
    srand(time(NULL));

    while (1) {
        dreamcatcher();
    }

    return 0;
}