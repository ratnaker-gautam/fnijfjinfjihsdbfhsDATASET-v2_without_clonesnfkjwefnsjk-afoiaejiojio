//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: Romeo and Juliet
#include <stdio.h>

void printHeart(int n) {
    // Upper part of the heart
    for (int i = n / 2; i <= n; i += 2) {
        for (int j = 1; j < n - i; j += 2) {
            printf(" ");
        }
        for (int j = 1; j <= i; j++) {
            printf("♥");
        }
        for (int j = 1; j <= n - i; j++) {
            printf(" ");
        }
        for (int j = 1; j <= i; j++) {
            printf("♥");
        }
        printf("\n");
    }
    
    // Lower part of the heart
    for (int i = n; i >= 1; i--) {
        for (int j = i; j < n; j++) {
            printf(" ");
        }
        for (int j = 1; j <= (i * 2) - 1; j++) {
            printf("♥");
        }
        printf("\n");
    }
}

void printRomeo() {
    printf("Romeo, oh Romeo, wherefore art thou Romeo?\n");
    printf("A love like this, it transcends all age,\n");
    printf("In patterns of hearts, our passions on stage.\n");
}

void printJuliet() {
    printf("Juliet, sweet light, our nights intertwined,\n");
    printf("With dreams of forever, in a world so blind.\n");
}

int main() {
    int n = 6;
    
    printRomeo();
    
    printf("\nA Heart of Love:\n");
    printHeart(n);
    
    printJuliet();
    
    printf("\nA Tale of Woe, yet our love doth remain,\n");
    printf("Amidst the green feud, forever our bane.\n");
    
    int numLines = 10;
    for (int i = 1; i <= numLines; i++) {
        for (int j = 1; j <= i; j++) {
            printf("♥ ");
        }
        printf("\n");
    }

    printf("\nFinale:\n");
    for (int i = numLines; i >= 1; i--) {
        for (int j = 1; j <= i; j++) {
            printf("♥ ");
        }
        printf("\n");
    }

    printf("\nThus concludes, our ardent interlude,\n");
    printf("With love as our guide, forever imbued.\n");

    return 0;
}