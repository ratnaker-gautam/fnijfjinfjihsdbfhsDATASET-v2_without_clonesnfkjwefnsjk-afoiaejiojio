//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int option, randomNumber;
    srand(time(NULL));

    printf("Welcome to the C Automated Fortune Teller!\n");
    printf("Please choose an option:\n");
    printf("1. Love and Relationship\n");
    printf("2. Career and Work\n");
    printf("3. Health and Fitness\n");
    printf("4. Finance and Wealth\n");
    printf("5. General Fortune\n");

    scanf("%d", &option);

    switch (option) {
        case 1:
            randomNumber = rand() % 10;
            if (randomNumber == 1) {
                printf("Your love life will be full of passion and excitement!\n");
            } else if (randomNumber == 2) {
                printf("You will find true love soon!\n");
            } else if (randomNumber == 3) {
                printf("Your relationship will go through a rough patch, but you will overcome it!\n");
            } else if (randomNumber == 4) {
                printf("You will experience a blissful love life!\n");
            } else if (randomNumber == 5) {
                printf("Your love life will be filled with drama and tension!\n");
            } else if (randomNumber == 6) {
                printf("You will have a strong and supportive relationship!\n");
            } else if (randomNumber == 7) {
                printf("You will experience a fulfilling love life!\n");
            } else if (randomNumber == 8) {
                printf("You will have a challenging love life!\n");
            } else if (randomNumber == 9) {
                printf("Your love life will be full of surprises!\n");
            } else {
                printf("Your love life will be full of adventures!\n");
            }
            break;
        case 2:
            randomNumber = rand() % 10;
            if (randomNumber == 1) {
                printf("Your career will be full of opportunities!\n");
            } else if (randomNumber == 2) {
                printf("You will achieve great success in your career!\n");
            } else if (randomNumber == 3) {
                printf("You will experience a challenging career!\n");
            } else if (randomNumber == 4) {
                printf("Your career will be full of obstacles!\n");
            } else if (randomNumber == 5) {
                printf("You will have a fulfilling career!\n");
            } else if (randomNumber == 6) {
                printf("You will experience a stable career!\n");
            } else if (randomNumber == 7) {
                printf("Your career will be full of ups and downs!\n");
            } else if (randomNumber == 8) {
                printf("You will have a successful career!\n");
            } else if (randomNumber == 9) {
                printf("Your career will be full of excitement!\n");
            } else {
                printf("You will have a challenging career!\n");
            }
            break;
        case 3:
            randomNumber = rand() % 10;
            if (randomNumber == 1) {
                printf("Your health will be in excellent condition!\n");
            } else if (randomNumber == 2) {
                printf("You will experience good health!\n");
            } else if (randomNumber == 3) {
                printf("You will have a healthy lifestyle!\n");
            } else if (randomNumber == 4) {
                printf("You will have a healthy diet!\n");
            } else if (randomNumber == 5) {
                printf("You will experience occasional health issues!\n");
            } else if (randomNumber == 6) {
                printf("You will have a balanced diet!\n");
            } else if (randomNumber == 7) {
                printf("You will have a healthy lifestyle!\n");
            } else if (randomNumber == 8) {
                printf("You will have a balanced diet!\n");
            } else if (randomNumber == 9) {
                printf("You will experience occasional health issues!\n");
            } else {
                printf("You will have a healthy lifestyle!\n");
            }
            break;
        case 4:
            randomNumber = rand() % 10;
            if (randomNumber == 1) {
                printf("Your finances will be in excellent condition!\n");
            } else if (randomNumber == 2) {
                printf("You will experience financial stability!\n");
            } else if (randomNumber == 3) {
                printf("You will have financial security!\n");
            } else if (randomNumber == 4) {
                printf("You will experience financial challenges!\n");
            } else if (randomNumber == 5) {
                printf("You will experience occasional financial difficulties!\n");
            } else if (randomNumber == 6) {
                printf("You will have financial stability!\n");
            } else if (randomNumber == 7) {
                printf("You will experience financial security!\n");
            } else if (randomNumber == 8) {
                printf("You will have financial security!\n");
            } else if (randomNumber == 9) {
                printf("You will experience financial challenges!\n");
            } else {
                printf("You will experience financial stability!\n");
            }
            break;
        case 5:
            randomNumber = rand() % 10;
            if (randomNumber == 1) {
                printf("Your future will be full of excitement!\n");
            } else if (randomNumber == 2) {
                printf("Your future will be full of surprises!\n");
            } else if (randomNumber == 3) {
                printf("Your future will be full of challenges!\n");
            } else if (randomNumber == 4) {
                printf("Your future will be full of adventure!\n");
            } else if (randomNumber == 5) {
                printf("Your future will be full of uncertainty!\n");
            } else if (randomNumber == 6) {
                printf("Your future will be full of surprises!\n");
            } else if (randomNumber == 7) {
                printf("Your future will be full of excitement!\n");
            } else if (randomNumber == 8) {
                printf("Your future will be full of surprises!\n");
            } else if (randomNumber == 9) {
                printf("Your future will be full of challenges!\n");
            } else {
                printf("Your future will be full of adventure!\n");
            }
            break;
        default:
            printf("Invalid option selected.\n");
            break;
    }

    printf("\nThank you for using the C Automated Fortune Teller!\n");

    return 0;
}