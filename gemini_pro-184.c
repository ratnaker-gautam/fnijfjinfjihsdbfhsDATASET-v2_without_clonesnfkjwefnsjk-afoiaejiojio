//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <openssl/sha.h>
#include <openssl/rand.h>

#define SALT_LEN 16
#define PASSWD_LEN 32

typedef struct {
  char name[128];
  char category[64];
  double amount;
  char date[16];
  char time[16];
} expense_t;

typedef struct {
  char name[128];
  char password[PASSWD_LEN];
  char salt[SALT_LEN];
} user_t;

static user_t user;
static expense_t expenses[1024];
static int num_expenses = 0;

static void hash_password(const char *password, char *hash, char *salt) {
  SHA256_CTX ctx;
  SHA256_Init(&ctx);
  SHA256_Update(&ctx, salt, SALT_LEN);
  SHA256_Update(&ctx, password, strlen(password));
  SHA256_Final((unsigned char *)hash, &ctx);
}

static int authenticate(const char *username, const char *password) {
  char hash[PASSWD_LEN];
  hash_password(password, hash, user.salt);
  return memcmp(hash, user.password, PASSWD_LEN) == 0;
}

static void add_expense(const char *name, const char *category, double amount, const char *date, const char *time) {
  strcpy(expenses[num_expenses].name, name);
  strcpy(expenses[num_expenses].category, category);
  expenses[num_expenses].amount = amount;
  strcpy(expenses[num_expenses].date, date);
  strcpy(expenses[num_expenses].time, time);
  num_expenses++;
}

static void print_expenses() {
  for (int i = 0; i < num_expenses; i++) {
    printf("%s | %s | %f | %s | %s\n", expenses[i].name, expenses[i].category, expenses[i].amount, expenses[i].date, expenses[i].time);
  }
}

static void init() {
  RAND_bytes((unsigned char *)user.salt, SALT_LEN);
  hash_password("password", user.password, user.salt);
}

int main() {
  init();

  char username[128];
  char password[PASSWD_LEN];
  printf("Enter username: ");
  scanf("%s", username);
  printf("Enter password: ");
  scanf("%s", password);

  if (!authenticate(username, password)) {
    printf("Invalid credentials\n");
    return 1;
  }

  int choice;
  do {
    printf("1. Add expense\n");
    printf("2. Print expenses\n");
    printf("3. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
      case 1:
        char name[128];
        char category[64];
        double amount;
        char date[16];
        char time[16];
        printf("Enter expense name: ");
        scanf("%s", name);
        printf("Enter expense category: ");
        scanf("%s", category);
        printf("Enter expense amount: ");
        scanf("%lf", &amount);
        printf("Enter expense date: ");
        scanf("%s", date);
        printf("Enter expense time: ");
        scanf("%s", time);
        add_expense(name, category, amount, date, time);
        break;
      case 2:
        print_expenses();
        break;
      case 3:
        break;
      default:
        printf("Invalid choice\n");
    }
  } while (choice != 3);

  return 0;
}