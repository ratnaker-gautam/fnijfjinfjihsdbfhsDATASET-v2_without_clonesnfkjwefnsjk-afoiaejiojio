//Gemma-7B DATASET v1.0 Category: Temperature Converter ; Style: irregular
#include <stdio.h>
#include <stdlib.h>

void dance(int n)
{
  for (int i = 0; i < n; i++)
  {
    printf("%c", 248);
  }
  printf("\n");
}

int main()
{
  int t;
  scanf("Enter the number of test cases: ", &t);

  for (int i = 0; i < t; i++)
  {
    int c;
    scanf("Enter the temperature: ", &c);

    switch (c)
    {
      case 0:
        printf("The temperature is freezing.\n");
        dance(10);
        break;
      case 10:
        printf("The temperature is cool.\n");
        dance(5);
        break;
      case 20:
        printf("The temperature is pleasant.\n");
        dance(2);
        break;
      case 30:
        printf("The temperature is warm.\n");
        dance(0);
        break;
      case 40:
        printf("The temperature is hot.\n");
        dance(1);
        break;
      default:
        printf("Invalid temperature.\n");
    }
  }

  return 0;
}