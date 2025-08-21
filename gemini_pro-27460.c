//GEMINI-pro DATASET v1.0 Category: Password Strength Checker ; Style: decentralized
// Define the password checking criteria
#define MIN_LENGTH 8
#define MAX_LENGTH 24
#define MIN_DIGITS 1
#define MIN_UPPERCASE 1
#define MIN_LOWERCASE 1
#define MIN_SPECIAL 1

// Prototype the password checking function
int check_password(const char *password);

// Define the main function
int main() {
  // Get the password from the user
  char password[MAX_LENGTH + 1];
  printf("Enter a password: ");
  scanf("%s", password);

  // Check the password strength
  int strength = check_password(password);

  // Print the password strength
  switch (strength) {
    case 0:
      printf("Very weak password\n");
      break;
    case 1:
      printf("Weak password\n");
      break;
    case 2:
      printf("Moderate password\n");
      break;
    case 3:
      printf("Strong password\n");
      break;
    case 4:
      printf("Very strong password\n");
      break;
  }

  return 0;
}

// Define the password checking function
int check_password(const char *password) {
  // Check the password length
  if (strlen(password) < MIN_LENGTH) {
    return 0;
  } else if (strlen(password) > MAX_LENGTH) {
    return 0;
  }

  // Check for digits
  int digits = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (isdigit(password[i])) {
      digits++;
    }
  }
  if (digits < MIN_DIGITS) {
    return 0;
  }

  // Check for uppercase letters
  int uppercase = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (isupper(password[i])) {
      uppercase++;
    }
  }
  if (uppercase < MIN_UPPERCASE) {
    return 0;
  }

  // Check for lowercase letters
  int lowercase = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (islower(password[i])) {
      lowercase++;
    }
  }
  if (lowercase < MIN_LOWERCASE) {
    return 0;
  }

  // Check for special characters
  int special = 0;
  for (int i = 0; i < strlen(password); i++) {
    if (ispunct(password[i])) {
      special++;
    }
  }
  if (special < MIN_SPECIAL) {
    return 0;
  }

  // If all criteria are met, return the password strength
  return 4;
}