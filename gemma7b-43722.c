//Gemma-7B DATASET v1.0 Category: Digital Diary ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int day = 1;
    int month = 1;
    int year = 2023;
    char name[20] = "John Doe";
    float balance = 1000.0;

    printf("Welcome, %s! Your current date is: %d/%d/%d\n", name, day, month, year);
    printf("Your current balance is: $%.2f\n", balance);

    // Record transactions
    int trans_amount = 0;
    char trans_desc[50] = "";

    printf("Enter the amount of the transaction: ");
    scanf("%d", &trans_amount);

    printf("Enter a description of the transaction: ");
    scanf("%s", trans_desc);

    // Calculate the new balance
    balance += trans_amount;

    // Print the new balance
    printf("Your new balance is: $%.2f\n", balance);

    // Save the transaction
    FILE *fp = fopen("transactions.txt", "a");
    fprintf(fp, "%d/%d/%d, %s, $%d\n", day, month, year, trans_desc, trans_amount);
    fclose(fp);

    // Increment the day
    day++;

    // Repeat the above steps for the remaining days of the month
    while (day <= 31)
    {
        printf("Welcome, %s! Your current date is: %d/%d/%d\n", name, day, month, year);
        printf("Your current balance is: $%.2f\n", balance);

        // Record transactions
        trans_amount = 0;
        trans_desc[0] = '\0';

        printf("Enter the amount of the transaction: ");
        scanf("%d", &trans_amount);

        printf("Enter a description of the transaction: ");
        scanf("%s", trans_desc);

        // Calculate the new balance
        balance += trans_amount;

        // Print the new balance
        printf("Your new balance is: $%.2f\n", balance);

        // Save the transaction
        fp = fopen("transactions.txt", "a");
        fprintf(fp, "%d/%d/%d, %s, $%d\n", day, month, year, trans_desc, trans_amount);
        fclose(fp);

        // Increment the day
        day++;
    }

    // End of the month
    month++;

    // Repeat the above steps for the remaining months of the year
    while (month <= 12)
    {
        // Increment the day
        day = 1;

        // Print the month and year
        printf("Welcome, %s! Your current date is: %d/%d/%d\n", name, day, month, year);

        // Print the current balance
        printf("Your current balance is: $%.2f\n", balance);

        // Record transactions
        trans_amount = 0;
        trans_desc[0] = '\0';

        // Get the transactions for the month
        printf("Enter the amount of the transaction: ");
        scanf("%d", &trans_amount);

        printf("Enter a description of the transaction: ");
        scanf("%s", trans_desc);

        // Calculate the new balance
        balance += trans_amount;

        // Print the new balance
        printf("Your new balance is: $%.2f\n", balance);

        // Save the transaction
        fp = fopen("transactions.txt", "a");
        fprintf(fp, "%d/%d/%d, %s, $%d\n", day, month, year, trans_desc, trans_amount);
        fclose(fp);

        // Increment the month
        month++;
    }

    // End of the year
    year++;

    // Print the end of the year message
    printf("Thank you for using the digital diary, %s! See you next year!\n", name);

    return 0;
}