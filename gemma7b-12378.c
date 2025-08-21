//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: automated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PASS_LEN 255

int main() {
  char pass[MAX_PASS_LEN];
  int i, pass_len, strength = 0;

  printf("Enter your password: ");
  fgets(pass, MAX_PASS_LEN, stdin);

  pass_len = strlen(pass);

  // Check for minimum length
  if (pass_len < 8) {
    printf("Error: Password must be at least 8 characters long.\n");
  } else {
    // Check for uppercase letter
    for (i = 0; i < pass_len; i++) {
      if (pass[i] >= 'A' && pass[i] <= 'Z') {
        strength++;
      }
    }

    // Check for lowercase letter
    for (i = 0; i < pass_len; i++) {
      if (pass[i] >= 'a' && pass[i] <= 'z') {
        strength++;
      }
    }

    // Check for number
    for (i = 0; i < pass_len; i++) {
      if (pass[i] >= '0' && pass[i] <= '9') {
        strength++;
      }
    }

    // Check for special character
    for (i = 0; i < pass_len; i++) {
      if (pass[i] >= '!' && pass[i] <= '~') {
        strength++;
      }
    }

    // Calculate strength percentage
    strength = (strength / pass_len) * 100;

    // Print strength
    printf("Password strength: %d%%", strength);
  }

  return 0;
}