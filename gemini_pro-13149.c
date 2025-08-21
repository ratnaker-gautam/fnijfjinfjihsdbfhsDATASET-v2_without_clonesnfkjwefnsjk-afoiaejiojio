//GEMINI-pro DATASET v1.0 Category: Syntax parsing ; Style: ephemeral
#include <stdio.h> 
#include <stdlib.h>

int main() {
  // Instead of using `printf`, let's define a macro that will print the returned value
  // This will make our code more concise and easier to read
  #define PRINT(x) printf("%s = %d\n", #x, x)

  int a = 10;
  int b = 20;
  int c = 30;
  int d = 40;

  // This is a simple expression that adds two numbers
  int sum = a + b;
  PRINT(sum); // Output: sum = 30

  // This is a more complex expression that subtracts two numbers and then multiplies the result by three
  int product = (b - a) * 3;
  PRINT(product); // Output: product = 30

  // This is a conditional expression that checks if a number is greater than another number
  int is_greater = (a > b);
  PRINT(is_greater); // Output: is_greater = 0

  // We can also use conditional expressions to assign values to variables
  int max = (a > b) ? a : b;
  PRINT(max); // Output: max = 20

  // This is a loop that prints the numbers from 1 to 10
  for (int i = 1; i <= 10; i++) {
    printf("%d\n", i);
  }

  // This is a while loop that continues to execute until a condition is met
  while (a < b) {
    a++;
  }
  PRINT(a); // Output: a = 20

  // This is a do-while loop that will execute at least once, even if the condition is false
  do {
    b--;
  } while (b > 0);
  PRINT(b); // Output: b = 0

  // This is a switch statement that executes different code depending on the value of a variable
  switch (a) {
    case 10:
      printf("a is 10\n");
      break;
    case 20:
      printf("a is 20\n");
      break;
    default:
      printf("a is not 10 or 20\n");
  }

  // This is a function that returns the sum of two numbers
  int add(int x, int y) {
    return x + y;
  }
  PRINT(add(a, b)); // Output: add(a, b) = 50

  // This is an array of numbers
  int numbers[] = {1, 2, 3, 4, 5};

  // This is a pointer to the first element in the array
  int *p = numbers;

  // We can use the pointer to access the elements in the array
  printf("%d\n", *p); // Output: 1

  // We can also use the pointer to modify the elements in the array
  *p = 10;
  printf("%d\n", numbers[0]); // Output: 10

  // This is a structure that contains two integers
  struct point {
    int x;
    int y;
  };

  // We can create a structure variable using the `.` operator
  struct point p1 = {10, 20};

  // We can access the members of the structure using the `->` operator
  printf("%d\n", p1.x); // Output: 10

  // We can also create a pointer to a structure
  struct point *p2 = &p1;

  // We can access the members of the structure through the pointer using the `->` operator
  printf("%d\n", p2->y); // Output: 20

  return 0;
}