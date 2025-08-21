//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: complete
void main() {
  int balance = 0;
  int amount;
  int option;
  char name[50];

  printf("Welcome to the Banking Record System!\n");
  printf("Enter your name: ");
  scanf("%s", name);
  printf("Enter your initial balance: ");
  scanf("%d", &balance);

  while (option != 4) {
    printf("1. Deposit\n");
    printf("2. Withdrawal\n");
    printf("3. Check balance\n");
    printf("4. Exit\n");
    scanf("%d", &option);

    switch (option) {
      case 1:
        printf("Enter the amount you want to deposit: ");
        scanf("%d", &amount);
        balance += amount;
        printf("Your new balance is %d\n", balance);
        break;
      case 2:
        printf("Enter the amount you want to withdraw: ");
        scanf("%d", &amount);
        if (amount > balance) {
          printf("Insufficient balance\n");
        } else {
          balance -= amount;
          printf("Your new balance is %d\n", balance);
        }
        break;
      case 3:
        printf("Your balance is %d\n", balance);
        break;
      case 4:
        printf("Thank you for using the Banking Record System!\n");
        break;
      default:
        printf("Invalid option\n");
        break;
    }
  }

  return 0;
}