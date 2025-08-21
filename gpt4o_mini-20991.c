//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: unmistakable
#include <stdio.h>

void printSpaces(int count) {
    for (int i = 0; i < count; i++) {
        printf(" ");
    }
}

void printAsterisks(int count) {
    for (int i = 0; i < count; i++) {
        printf("*");
    }
}

void printDiamond(int n) {
    // Upper part of the diamond
    for (int i = 0; i < n; i++) {
        printSpaces(n - i - 1);
        printAsterisks(2 * i + 1);
        printf("\n");
    }
    // Lower part of the diamond
    for (int i = n - 2; i >= 0; i--) {
        printSpaces(n - i - 1);
        printAsterisks(2 * i + 1);
        printf("\n");
    }
}

void printBorder(int n) {
    for (int i = 0; i < 2 * n + 1; i++) {
        printf("-");
    }
    printf("\n");
}

void printPatternWithTitle(char *title, int n) {
    printBorder(n);
    printf("%s\n", title);
    printBorder(n);
    printDiamond(n);
    printBorder(n);
}

int main() {
    int levels = 5; // Number of levels in the diamond pattern
    char title[] = "Diamond Pattern";
    
    printPatternWithTitle(title, levels);
    
    return 0;
}