//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char name[50];
    float balance;
    int shapeShiftMode;
} Account;

void shapeShift(Account *account) {
    int randomShape = rand() % 3;

    switch (randomShape) {
        case 0:
            strcpy(account->name, "Cylindrical Account");
            account->balance *= 1.05;
            break;
        case 1:
            strcpy(account->name, "Square Account");
            account->balance *= 0.95;
            break;
        case 2:
            strcpy(account->name, "Triangular Account");
            account->balance *= 1.1;
            break;
    }

    account->shapeShiftMode = randomShape;
}

int main() {
    srand(time(NULL));

    Account myAccount;
    strcpy(myAccount.name, "Default Account");
    myAccount.balance = 1000.0;

    int userInput;
    printf("Welcome to the Shape Shifting Banking System!\n");
    printf("Your current account balance is: $%.2f\n", myAccount.balance);

    while (1) {
        printf("\n1. Deposit\n2. Withdraw\n3. Shape Shift\n4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &userInput);

        switch (userInput) {
            case 1:
                printf("Enter the amount to deposit: ");
                float depositAmount;
                scanf("%f", &depositAmount);
                myAccount.balance += depositAmount;
                printf("Your new account balance is: $%.2f\n", myAccount.balance);
                break;
            case 2:
                printf("Enter the amount to withdraw: ");
                float withdrawAmount;
                scanf("%f", &withdrawAmount);
                if (myAccount.balance >= withdrawAmount) {
                    myAccount.balance -= withdrawAmount;
                    printf("Your new account balance is: $%.2f\n", myAccount.balance);
                } else {
                    printf("Insufficient funds!\n");
                }
                break;
            case 3:
                shapeShift(&myAccount);
                printf("Your account has been shape shifted! New name: %s, New balance: $%.2f\n", myAccount.name, myAccount.balance);
                break;
            case 4:
                printf("Thank you for using the Shape Shifting Banking System! Your final balance is: $%.2f\n", myAccount.balance);
                exit(0);
                break;
            default:
                printf("Invalid choice! Please try again.\n");
                break;
        }
    }

    return 0;
}