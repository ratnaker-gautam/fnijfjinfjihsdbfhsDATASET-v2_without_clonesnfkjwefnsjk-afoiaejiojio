//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: imaginative
#include <stdio.h>

void printSpace(int n) {
    for (int i = 0; i < n; i++)
        printf(" ");
}

void printStars(int n) {
    for (int i = 0; i < n; i++)
        printf("*");
}

void printSky(int height, int width) {
    for (int i = 0; i < height; i++) {
        printSpace((width - i) / 2); // Centering the stars
        printStars(i); 
        printf("\n");
    }
}

void printMoon(int posX, int lineCount) {
    for (int i = 0; i < lineCount; i++) {
        if (i == 0) {
            printSpace(posX);
            printf("   .--.\n");
        } else if (i == 1) {
            printSpace(posX);
            printf(" .'_\/_'.\n");
        } else if (i == 2) {
            printSpace(posX);
            printf("/  o  o  \\\n");
        } else if (i == 3) {
            printSpace(posX);
            printf("\\   ()   /\n");
        } else if (i == 4) {
            printSpace(posX);
            printf(" `~'---'~'\n");
        }
    }
}

void printGround(int width) {
    for (int i = 0; i < width; i++)
        printf("-");
    printf("\n");
}

int main() {
    int height = 10;
    int width = height * 2;
    
    // Print the starry sky
    printSky(height, width);

    // Print the moon at a fixed position
    printMoon(5, 5);

    // Print the ground
    printGround(width);

    // The stars scattered over the sky
    printf("\nStars twinkling in the sky:\n");
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (rand() % 5 == 0) // Randomly place stars
                printf("*");
            else
                printf(" ");
        }
        printf("\n");
    }
    
    // Adding some shooting stars
    printf("\nLook, shooting stars!\n");
    for (int i = 0; i < 5; i++) {
        int shootPos = rand() % width;
        printSpace(shootPos);
        printf("  *\n");
        printSpace(shootPos - 1);
        printf(" *\n");
        printSpace(shootPos - 2);
        printf("*\n");
    }

    printf("\nAn imaginative night sky painted in the stars!\n");
    
    return 0;
}