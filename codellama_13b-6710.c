//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: inquisitive
void main() {
    int option;
    char name[50];
    char account_type;
    double balance = 0.0;
    double amount;
    double withdraw_amount;
    double deposit_amount;
    char input;
    char choice;

    // Welcome message
    printf("Welcome to our banking record system!\n");
    printf("Please enter your name: ");
    scanf("%s", name);
    printf("What kind of account do you want to open? (C/S): ");
    scanf(" %c", &account_type);
    printf("Your account has been opened successfully!\n");

    // Main menu
    while (1) {
        printf("What would you like to do?\n");
        printf("1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Check balance\n");
        printf("4. Exit\n");
        scanf("%d", &option);

        switch (option) {
            case 1:
                printf("Enter the amount you want to deposit: ");
                scanf("%lf", &deposit_amount);
                balance += deposit_amount;
                printf("Your new balance is $%.2f\n", balance);
                break;
            case 2:
                printf("Enter the amount you want to withdraw: ");
                scanf("%lf", &withdraw_amount);
                if (withdraw_amount <= balance) {
                    balance -= withdraw_amount;
                    printf("Your new balance is $%.2f\n", balance);
                } else {
                    printf("You do not have enough funds to withdraw that amount.\n");
                }
                break;
            case 3:
                printf("Your current balance is $%.2f\n", balance);
                break;
            case 4:
                printf("Thank you for using our banking record system!\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
}