//Gemma-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: real-life
#include "stdio.h"
#include "stdlib.h"

#define MAX 10

void main()
{
  int i, j, k, l, n, m, v[MAX], r[MAX], c[MAX];

  printf("Enter the number of circuits: ");
  scanf("%d", &n);

  for (i = 0; i < n; i++)
  {
    printf("Enter the number of resistors in the circuit: ");
    scanf("%d", &m);

    for (j = 0; j < m; j++)
    {
      printf("Enter the resistance of the resistor (in ohms): ");
      scanf("%d", &r[j]);
    }

    printf("Enter the voltage of the source (in volts): ");
    scanf("%d", &v[i]);

    c[i] = calculate_current(r, v[i]);
  }

  for (i = 0; i < n; i++)
  {
    printf("The current flowing through the circuit is: %.2f amperes\n", c[i]);
  }

  return 0;
}

int calculate_current(int *r, int v)
{
  int i, total_resistance, current;

  total_resistance = 0;
  for (i = 0; i < MAX; i++)
  {
    if (r[i] != 0)
    {
      total_resistance += r[i];
    }
  }

  current = v / total_resistance;

  return current;
}