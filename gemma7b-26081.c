//Gemma-7B DATASET v1.0 Category: Password Strength Checker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <time.h>

#define MAX_PASS_LEN 128

typedef struct CrackMe {
  char username[64];
  char password[MAX_PASS_LEN];
  time_t timestamp;
} CrackMe;

int main() {
  CrackMe crackme;
  char pass[MAX_PASS_LEN];
  int pass_len;

  system("/bin/clear");

  // Get the password from the user
  printf("Enter your password: ");
  pass_len = getpass(pass);

  // Check if the password is strong
  if (!is_strong_password(pass, pass_len)) {
    printf("Your password is not strong. Please use a stronger password.\n");
  } else {
    printf("Your password is strong.\n");

    // Store the password in the crackme structure
    strcpy(crackme.password, pass);

    // Get the current timestamp
    crackme.timestamp = time(NULL);

    // Write the crackme structure to a file
    write_crackme(crackme);
  }

  return 0;
}

int is_strong_password(char *pass, int pass_len) {
  if (pass_len < 8) {
    return 0;
  }

  // Check for uppercase letters
  if (!has_upper(pass)) {
    return 0;
  }

  // Check for lowercase letters
  if (!has_lower(pass)) {
    return 0;
  }

  // Check for numbers
  if (!has_number(pass)) {
    return 0;
  }

  // Check for special characters
  if (!has_special_char(pass)) {
    return 0;
  }

  return 1;
}

void write_crackme(CrackMe *crackme) {
  FILE *fp;
  fp = fopen("crackme.txt", "a");
  fprintf(fp, "%s\n%s\n%ld\n", crackme->username, crackme->password, crackme->timestamp);
  fclose(fp);
}

int has_upper(char *pass) {
  for (int i = 0; pass[i] != '\0'; i++) {
    if (pass[i] >= 'A' && pass[i] <= 'Z') {
      return 1;
    }
  }
  return 0;
}

int has_lower(char *pass) {
  for (int i = 0; pass[i] != '\0'; i++) {
    if (pass[i] >= 'a' && pass[i] <= 'z') {
      return 1;
    }
  }
  return 0;
}

int has_number(char *pass) {
  for (int i = 0; pass[i] != '\0'; i++) {
    if (pass[i] >= '0' && pass[i] <= '9') {
      return 1;
    }
  }
  return 0;
}

int has_special_char(char *pass) {
  for (int i = 0; pass[i] != '\0'; i++) {
    if (pass[i] >= '!' && pass[i] <= '~') {
      return 1;
    }
  }
  return 0;
}