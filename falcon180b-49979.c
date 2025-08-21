//Falcon-180B DATASET v1.0 Category: Recursive ; Style: Romeo and Juliet
#include <stdio.h>

// Function to print the Romeo and Juliet story
void printStory(int chapter, int verse) {
    static int lastChapter = -1; // Keep track of the last chapter printed

    if (chapter!= lastChapter) { // If a new chapter has started
        printf("\nChapter %d:\n", chapter);
        lastChapter = chapter; // Update the last chapter printed
    }

    switch (verse) {
        case 1:
            printf("In fair Verona, where we lay our scene,\n");
            break;
        case 2:
            printf("Two households, both alike in dignity,\n");
            break;
        case 3:
            printf("From ancient grudge break to new mutiny,\n");
            break;
        case 4:
            printf("Where civil blood makes civil hands unclean.\n");
            break;
        case 5:
            printf("From forth the fatal loins of these two foes\n");
            printf("A pair of star-cross'd lovers take their life;\n");
            break;
        case 6:
            printf("Whose misadventur'd piteous overthrows\n");
            printf("Doth with their death bury their parents' strife.\n");
            break;
        case 7:
            printf("The fearful passage of their death-mark'd love,\n");
            printf("And the continuance of their parents' rage,\n");
            printf("Which, but their children's end, nought could remove,\n");
            break;
        case 8:
            printf("Is now the two hours' traffic of our stage;\n");
            printf("The which if you with patient ears attend,\n");
            printf("What here shall miss, our toil shall strive to mend.\n");
            break;
        default:
            printf("Invalid verse number.\n");
            break;
    }
}

int main() {
    int chapter = 1;
    int verse = 1;

    while (verse <= 8) { // Print all verses of the first chapter
        printStory(chapter, verse);
        verse++;
    }

    return 0;
}