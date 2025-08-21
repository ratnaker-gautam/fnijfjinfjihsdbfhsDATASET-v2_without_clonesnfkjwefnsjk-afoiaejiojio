//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

int main(void) {
   int i, j, k, n, m;
   double x, y, z;
   char str[100];
   struct tm date;

   printf("Enter a number: ");
   scanf("%d", &n);

   for (i = 1; i <= n; i++) {
      printf("%d x %d = %d\n", i, i, i * i);
   }

   printf("Enter two numbers separated by space: ");
   scanf("%lf %lf", &x, &y);

   z = x + y;
   printf("Sum of %.2lf and %.2lf is %.2lf\n", x, y, z);

   z = x - y;
   printf("Difference of %.2lf and %.2lf is %.2lf\n", x, y, z);

   z = x * y;
   printf("Product of %.2lf and %.2lf is %.2lf\n", x, y, z);

   z = x / y;
   printf("Quotient of %.2lf and %.2lf is %.2lf\n", x, y, z);

   z = pow(x, y);
   printf("%.2lf raised to the power %.2lf is %.2lf\n", x, y, z);

   printf("Enter a string: ");
   scanf("%s", str);

   for (i = 0; str[i]!= '\0'; i++) {
      if (isalpha(str[i])) {
         str[i] = toupper(str[i]);
      }
   }

   printf("The string in uppercase is: %s\n", str);

   time_t now = time(NULL);
   localtime_r(&now, &date);

   printf("Current date and time: %s", asctime(&date));

   return 0;
}