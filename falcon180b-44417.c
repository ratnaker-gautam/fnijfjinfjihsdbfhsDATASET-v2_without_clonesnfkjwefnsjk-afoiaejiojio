//Falcon-180B DATASET v1.0 Category: Pattern printing ; Style: romantic
#include <stdio.h>

int main() {

    // Our love is like an array,
    // Filled with memories, some happy, some gray.
    int i, j;
    for(i=0; i<4; i++) {
        for(j=0; j<4; j++) {
            printf("*");
        }
        printf("\n");
    }

    // Our love is like a loop,
    // Endless, infinite, it makes my heart swoop.
    for(i=0; i<4; i++) {
        for(j=3; j>0; j--) {
            printf("*");
        }
        printf("\n");
    }

    // Our love is like a switch,
    // It can be on or off, but my heart will never glitch.
    switch(4) {
        case 1:
            printf("I love you");
            break;
        case 2:
            printf("You're my everything");
            break;
        case 3:
            printf("My heart beats for you");
            break;
        default:
            printf("I'm sorry, I can't think of anything else to say");
            break;
    }

    // Our love is like a function,
    // It takes in two parameters, me and you, and returns affection.
    int addLove(int x, int y) {
        return x + y;
    }

    int main() {
        int a = 5;
        int b = 7;
        int sum = addLove(a, b);
        printf("Our love is %d", sum);
        return 0;
    }

    // Our love is like a program,
    // It has its ups and downs, but it always runs smoothly in the end.
    return 0;
}