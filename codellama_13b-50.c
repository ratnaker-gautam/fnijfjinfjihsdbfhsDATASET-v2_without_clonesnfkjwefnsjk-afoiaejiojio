//Code Llama-13B DATASET v1.0 Category: Password Strength Checker ; Style: introspective
// Introspective Password Strength Checker
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 16
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_NUMBERS 1
#define MIN_SYMBOLS 1

int main() {
  char password[MAX_PASSWORD_LENGTH + 1];
  int password_length;
  int uppercase = 0, lowercase = 0, numbers = 0, symbols = 0;

  printf("Enter your password: ");
  fgets(password, sizeof(password), stdin);
  password_length = strlen(password);

  if (password_length < MIN_PASSWORD_LENGTH) {
    printf("Password must be at least %d characters long.\n", MIN_PASSWORD_LENGTH);
    return 1;
  }

  for (int i = 0; i < password_length; i++) {
    if (isupper(password[i])) {
      uppercase++;
    } else if (islower(password[i])) {
      lowercase++;
    } else if (isdigit(password[i])) {
      numbers++;
    } else if (!isalnum(password[i])) {
      symbols++;
    }
  }

  if (uppercase < MIN_UPPERCASE) {
    printf("Password must contain at least %d uppercase letters.\n", MIN_UPPERCASE);
  }
  if (lowercase < MIN_LOWERCASE) {
    printf("Password must contain at least %d lowercase letters.\n", MIN_LOWERCASE);
  }
  if (numbers < MIN_NUMBERS) {
    printf("Password must contain at least %d numbers.\n", MIN_NUMBERS);
  }
  if (symbols < MIN_SYMBOLS) {
    printf("Password must contain at least %d symbols.\n", MIN_SYMBOLS);
  }

  if (uppercase >= MIN_UPPERCASE && lowercase >= MIN_LOWERCASE && numbers >= MIN_NUMBERS && symbols >= MIN_SYMBOLS) {
    printf("Password is strong!\n");
  } else {
    printf("Password is weak.\n");
  }

  return 0;
}