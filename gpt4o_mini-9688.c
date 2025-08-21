//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void intro() {
    printf("=========================================\n");
    printf("                ROMEO & JULIET         \n");
    printf("          A Text-Based Adventure Game   \n");
    printf("=========================================\n");
    printf("You are in Verona, separated by the bitter feud between the Montagues and Capulets.\n");
    printf("Your love can change destiny itself. Will it be a tale of love or tragedy?\n\n");
    printf("Press Enter to continue...\n");
    getchar();
}

void choice_one() {
    int choice;
    printf("You are at the Capulet's ball. You see Juliet across the room.\n");
    printf("1. Approach Juliet.\n");
    printf("2. Stay in the shadows.\n");
    printf("Choose (1 or 2): ");
    scanf("%d", &choice);
    if (choice == 1) {
        choice_two();
    } else {
        printf("You chose to stay hidden. Juliet leaves the ball with a heavy heart.\n");
        printf("Your love remains unspoken. GAME OVER.\n");
        exit(0);
    }
}

void choice_two() {
    int choice;
    printf("You approach Juliet. She looks surprised yet intrigued.\n");
    printf("1. Dance with Juliet.\n");
    printf("2. Whisper sweet nothings.\n");
    printf("Choose (1 or 2): ");
    scanf("%d", &choice);
    if (choice == 1) {
        choice_three();
    } else {
        printf("Your sweet words enchant her, but Lady Capulet summons her away.\n");
        printf("You are left longing for a love that might never be. GAME OVER.\n");
        exit(0);
    }
}

void choice_three() {
    int choice;
    printf("You dance gracefully with Juliet, hearts intertwined in rhythm.\n");
    printf("1. Steal a kiss.\n");
    printf("2. Ask her to meet you secretly.\n");
    printf("Choose (1 or 2): ");
    scanf("%d", &choice);
    if (choice == 1) {
        printf("The kiss ignites a flame of passion, but the watchful eyes of Tybalt catch you!\n");
        printf("Flee from the scene! Will you...\n");
        printf("1. Run to the garden.\n");
        printf("2. Hide in a nearby room.\n");
        printf("Choose (1 or 2): ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("You find refuge in the garden. Tybalt cannot find you.\n");
            printf("Your love blossoms as you share whispered secrets under the stars.\n");
            printf("LOVE TRIUMPHS! GAME OVER.\n");
        } else {
            printf("In the shadows, you are discovered by Tybalt!\n");
            printf("A duel ensues, and your fate is sealed! TRAGEDY STRIKES! GAME OVER.\n");
        }
    } else {
        printf("You invite her to a secret meeting. She blushes and says yes!\n");
        printf("You meet under the moonlight, exchanging vows of eternal love.\n");
        printf("But fate is cruel. Will you...\n");
        printf("1. Plan an escape to Mantua.\n");
        printf("2. Tell your parents about your love.\n");
        printf("Choose (1 or 2): ");
        scanf("%d", &choice);
        if (choice == 1) {
            printf("You plan your escape. The night of departure, fate intervenes.\n");
            printf("But you overcome the obstacles and start a new life together!\n");
            printf("LOVE TRIUMPHS! GAME OVER.\n");
        } else {
            printf("You bravely confront your family. They disapprove, leading to chaos.\n");
            printf("The feud reignites, and both families suffer loss. TRAGEDY STRIKES! GAME OVER.\n");
        }
    }
}

int main() {
    intro();
    choice_one();
    return 0;
}