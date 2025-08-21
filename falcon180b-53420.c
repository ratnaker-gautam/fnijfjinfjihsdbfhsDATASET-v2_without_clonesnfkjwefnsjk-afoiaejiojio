//Falcon-180B DATASET v1.0 Category: Binary Converter ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

int main() {
  char input[100];
  int i = 0;
  int j = 0;
  int bin_num[33];
  int dec_num;

  // Get user input
  printf("Enter a decimal number: ");
  fgets(input, 100, stdin);

  // Remove newline character from input
  input[strcspn(input, "\n")] = '\0';

  // Check if input is a valid decimal number
  for (i = 0; i < strlen(input); i++) {
    if (!isdigit(input[i])) {
      printf("Invalid input. Please enter a valid decimal number.\n");
      return 1;
    }
  }

  // Convert decimal to binary
  dec_num = atoi(input);
  while (dec_num > 0) {
    bin_num[j] = dec_num % 2;
    dec_num = dec_num / 2;
    j++;
  }

  // Reverse binary number
  for (i = 0; i < j / 2; i++) {
    int temp = bin_num[i];
    bin_num[i] = bin_num[j - i - 1];
    bin_num[j - i - 1] = temp;
  }

  // Print binary number
  printf("Binary number: ");
  for (i = 0; i < j; i++) {
    printf("%d", bin_num[i]);
  }

  return 0;
}