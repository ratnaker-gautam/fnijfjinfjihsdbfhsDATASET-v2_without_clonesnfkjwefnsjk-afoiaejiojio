//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct BankRecord {
    char name[20];
    int account_no;
    float balance;
} BankRecord;

int main() {
    BankRecord records[MAX];
    int i, account_no, choice;
    float amount;

    for (i = 0; i < MAX; i++) {
        records[i].account_no = -1;
    }

    while (1) {
        printf("\nWelcome to the Bank Record System!");
        printf("\nPlease select an option:");
        printf("\n1. Create a new account");
        printf("\n2. Deposit money");
        printf("\n3. Withdraw money");
        printf("\n4. Transfer money");
        printf("\n5. Exit");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter your name: ");
                scanf("%s", records[i].name);
                records[i].account_no = account_no++;
                records[i].balance = 0;
                printf("Your account number is: %d", records[i].account_no);
                break;
            case 2:
                printf("Enter your account number: ");
                scanf("%d", &account_no);
                for (i = 0; i < MAX; i++) {
                    if (records[i].account_no == account_no) {
                        printf("Enter the amount you want to deposit: ");
                        scanf("%f", &amount);
                        records[i].balance += amount;
                        printf("Your new balance is: %f", records[i].balance);
                        break;
                    }
                }
                break;
            case 3:
                printf("Enter your account number: ");
                scanf("%d", &account_no);
                for (i = 0; i < MAX; i++) {
                    if (records[i].account_no == account_no) {
                        printf("Enter the amount you want to withdraw: ");
                        scanf("%f", &amount);
                        if (amount <= records[i].balance) {
                            records[i].balance -= amount;
                            printf("Your new balance is: %f", records[i].balance);
                        } else {
                            printf("Insufficient funds");
                        }
                        break;
                    }
                }
                break;
            case 4:
                printf("Enter your account number: ");
                scanf("%d", &account_no);
                for (i = 0; i < MAX; i++) {
                    if (records[i].account_no == account_no) {
                        printf("Enter the recipient's account number: ");
                        scanf("%d", &account_no);
                        printf("Enter the amount you want to transfer: ");
                        scanf("%f", &amount);
                        for (i = 0; i < MAX; i++) {
                            if (records[i].account_no == account_no) {
                                records[i].balance += amount;
                                records[i].balance -= amount;
                                printf("Transfer successful");
                                break;
                            }
                        }
                        break;
                    }
                }
                break;
            case 5:
                printf("Thank you for using the Bank Record System!");
                exit(0);
                break;
            default:
                printf("Invalid choice");
                break;
        }
    }

    return 0;
}