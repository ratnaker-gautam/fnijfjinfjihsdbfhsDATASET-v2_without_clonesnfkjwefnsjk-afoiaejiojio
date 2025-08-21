//GPT-4o-mini DATASET v1.0 Category: Text-Based Adventure Game ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void print_intro() {
    printf("Welcome to the tragic tale of Romeo and Juliet!\n");
    printf("You are Romeo, torn between love and family.\n");
}

void choice_one() {
    int choice;
    printf("You meet Juliet in the Capulet garden, do you...\n");
    printf("1. Kiss her \n");
    printf("2. Whisper sweet nothings\n");
    printf("Your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You kiss Juliet passionately under the moonlight. Love blooms!\n");
        printf("However, you hear the footsteps of her family approaching...\n");
        printf("What do you do?\n");
        choice_two();
    } else {
        printf("You whisper sweet words to her heart, and momentarily, time stands still.\n");
        printf("However, her cousin, Tybalt, notices and grows angry! He confronts you.\n");
        choice_three();
    }
}

void choice_two() {
    int choice;
    printf("1. Run away from the garden.\n");
    printf("2. Face the family bravely.\n");
    printf("Your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You successfully escape the garden but your heart aches for Juliet.\n");
        printf("Hours later, you will meet again...\n");
    } else {
        printf("You stand your ground. The Capulet family is furious!\n");
        printf("Tybalt challenges you to a duel!\n");
        choice_four();
    }
}

void choice_three() {
    int choice;
    printf("1. Challenge Tybalt to a duel.\n");
    printf("2. Apologize and leave quietly.\n");
    printf("Your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("A fierce duel ensues, but Tybalt is a skilled swordsman!\n");
        printf("You fight bravely but suffer a serious injury.\n");
        printf("As you lie wounded, you think of Juliet.\n");
        game_over();
    } else {
        printf("You leave quietly, but your heart feels heavy with unexpressed love.\n");
        printf("You decide to write Juliet a letter instead...\n");
        game_continue();
    }
}

void choice_four() {
    int choice;
    printf("1. Fight with all your strength.\n");
    printf("2. Call for help from Benvolio.\n");
    printf("Your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You fight valiantly but are outmatched by Tybalt.\n");
        printf("You are defeated and face a grave fate.\n");
        game_over();
    } else {
        printf("You call for help and Benvolio arrives just in time!\n");
        printf("Together, you overpower Tybalt. Peace is restored for now...\n");
        game_continue();
    }
}

void game_continue() {
    int choice;
    printf("Days pass, and you plan to elope with Juliet.\n");
    printf("1. Sneak away to Friar Laurence for a plan.\n");
    printf("2. Tell your family about Juliet.\n");
    printf("Your choice: ");
    scanf("%d", &choice);

    if (choice == 1) {
        printf("You sneak away and share your love for Juliet with Friar Laurence.\n");
        printf("He agrees to help, leading you to a secret marriage.\n");
        printf("Triumph! Your love prevails!\n");
        game_won();
    } else {
        printf("You tell your family who are outraged! They forbid you to see her again.\n");
        printf("Your heart breaks as you realize the depth of family loyalty.\n");
        game_over();
    }
}

void game_over() {
    printf("Game Over. The tragic love story ends...\n");
    printf("Would you like to play again? (1 - Yes, 0 - No): ");
    int choice;
    scanf("%d", &choice);
    if (choice) {
        main();
    } else {
        printf("Thank you for playing! Farewell.\n");
        exit(0);
    }
}

void game_won() {
    printf("Congratulations! You have successfully eloped with Juliet!\n");
    printf("You find happiness together, defying the odds of family feud.\n");
    printf("The story of your love will be legendary! \n");
    printf("Would you like to play again? (1 - Yes, 0 - No): ");
    int choice;
    scanf("%d", &choice);
    if (choice) {
        main();
    } else {
        printf("Thank you for playing! May love always prevail!\n");
        exit(0);
    }
}

int main() {
    print_intro();
    choice_one();
    return 0;
}