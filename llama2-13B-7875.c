//LLAMA2-13B DATASET v1.0 Category: Pattern printing ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SORRY 0
#define NOT_SORRY 1

int main() {
    int sorry = SORRY;

    // The program starts here
    printf("Welcome to the land of puzzles and mysteries!\n");

    // The first riddle:
    printf("What has keys but can't open locks?\n");
    sorry = (sorry == NOT_SORRY) ? 0 : 1;
    if (sorry == 0) {
        printf("The answer is 'a keyboard'! You are correct, proceed to the next riddle.\n");
    } else {
        printf("Oh no! The answer is 'a keyboard'! You have failed the first riddle. Better luck next time...\n");
        return 1;
    }

    // The second riddle:
    printf("What has a face but no eyes, nose, or mouth?\n");
    sorry = (sorry == NOT_SORRY) ? 0 : 1;
    if (sorry == 0) {
        printf("The answer is 'a clock'! You are correct, proceed to the next riddle.\n");
    } else {
        printf("Oh no! The answer is 'a clock'! You have failed the second riddle. Better luck next time...\n");
        return 1;
    }

    // The third riddle:
    printf("What can be broken, but never held?\n");
    sorry = (sorry == NOT_SORRY) ? 0 : 1;
    if (sorry == 0) {
        printf("The answer is 'a promise'! You are correct, proceed to the next riddle.\n");
    } else {
        printf("Oh no! The answer is 'a promise'! You have failed the third riddle. Better luck next time...\n");
        return 1;
    }

    // The final riddle:
    printf("What has a head, a tail, but no body?\n");
    sorry = (sorry == NOT_SORRY) ? 0 : 1;
    if (sorry == 0) {
        printf("The answer is 'a coin'! Congratulations, you have solved all the riddles and passed the test!\n");
    } else {
        printf("Oh no! The answer is 'a coin'! You have failed the final riddle. Better luck next time...\n");
        return 1;
    }

    return 0;
}