//LLAMA2-13B DATASET v1.0 Category: Database simulation ; Style: irregular
// Irregularly styled C database simulation program

// Define a struct to store customer information
struct customer {
  int id;
  int balance;
};

// Define an array to store customer information
struct customer customers[5] = {
  {1, 1000}, // Alice
  {2, 2000}, // Bob
  {3, 3000}, // Charlie
  {4, 4000}, // David
  {5, 5000}  // Eve
};

// Define a function to deposit money
void deposit(int id, int amount) {
  customers[id].balance += amount;
}

// Define a function to withdraw money
void withdraw(int id, int amount) {
  if (customers[id].balance >= amount) {
    customers[id].balance -= amount;
  } else {
    printf("Insufficient balance! \n");
  }
}

// Define a function to display the current balance of each customer
void display_balance() {
  int i;
  for (i = 0; i < 5; i++) {
    printf("%d: %d\n", customers[i].id, customers[i].balance);
  }
}

int main() {
  // Deposit and withdraw money
  deposit(1, 500);
  deposit(2, 2000);
  withdraw(1, 300);
  withdraw(2, 1000);

  // Display the current balance of each customer
  display_balance();

  return 0;
}