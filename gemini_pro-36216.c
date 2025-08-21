//GEMINI-pro DATASET v1.0 Category: Log analysis ; Style: random
#include <stdio.h>

typedef struct {
  char *name;
  int val;
} LogItem;

int main() {
  // Define a log of 10 items
  LogItem log[10];

  // Initialize the log items with random values
  for (int i = 0; i < 10; i++) {
    log[i].name = (char *)malloc(10 * sizeof(char));
    sprintf(log[i].name, "Item %d", i);
    log[i].val = rand() % 100;
  }

  // Print the log items in a pretty table
  printf("** Log of Items **\n");
  printf("| Name | Value |\n");
  printf("|---|---|");
  for (int i = 0; i < 10; i++) {
    printf("\n| %s | %d |", log[i].name, log[i].val);
  }
  printf("\n\n");

  // ** Do something with the log items **

  // Compute the sum of the values
  int sum = 0;
  for (int i = 0; i < 10; i++) {
    sum += log[i].val;
  }

  // Compute the average of the values
  double average = (double)sum / 10;

  // Print the sum and average of the values
  printf("Sum of values: %d\n", sum);
  printf("Average of values: %.2f\n", average);

  // ** Cleanup **

  // Free the memory allocated for the log item names
  for (int i = 0; i < 10; i++) {
    free(log[i].name);
  }

  return 0;
}