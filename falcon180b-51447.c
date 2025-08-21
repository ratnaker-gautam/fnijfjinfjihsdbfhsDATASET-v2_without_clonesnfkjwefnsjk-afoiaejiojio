//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: scientific
#include<stdio.h>
#include<math.h>
#include<stdlib.h>
#include<string.h>

#define PI 3.14159265358979323846

int main()
{
  double P, R, T, I, n, m, d;
  char choice;
  int flag = 0;

  printf("Welcome to the Mortgage Calculator\n");
  printf("Enter the principal amount: ");
  scanf("%lf",&P);
  printf("Enter the interest rate: ");
  scanf("%lf",&R);
  printf("Enter the term of the loan in years: ");
  scanf("%lf",&T);

  if(R < 0 || T < 0)
  {
    printf("Invalid input. Interest rate and term of the loan should be greater than or equal to zero.\n");
    return 0;
  }

  I = R/1200;
  n = T*12;
  m = P*I*(pow((1+I),n))/((1+I)*n-1);
  d = P-m;

  printf("\nMonthly Payment: $%.2lf\n", m);
  printf("Total Interest: $%.2lf\n", d);
  printf("Amortization Schedule:\n");

  for(int i=1; i<=n; i++)
  {
    printf("%d ", i);
    for(int j=1; j<=12; j++)
    {
      if(i%12 == j)
      {
        printf("$%.2lf ", m);
      }
      else
      {
        printf("$%.2lf ", 0);
      }
    }
    printf("\n");
  }

  printf("\nDo you want to save the output to a file? (y/n) ");
  scanf(" %c",&choice);

  if(choice == 'y' || choice == 'Y')
  {
    FILE *fp;
    fp = fopen("output.txt", "w");

    if(fp == NULL)
    {
      printf("Unable to create file.\n");
    }
    else
    {
      fprintf(fp, "Monthly Payment: $%.2lf\n", m);
      fprintf(fp, "Total Interest: $%.2lf\n", d);
      fprintf(fp, "Amortization Schedule:\n");

      for(int i=1; i<=n; i++)
      {
        fprintf(fp, "%d ", i);
        for(int j=1; j<=12; j++)
        {
          if(i%12 == j)
          {
            fprintf(fp, "$%.2lf ", m);
          }
          else
          {
            fprintf(fp, "$%.2lf ", 0);
          }
        }
        fprintf(fp, "\n");
      }

      fprintf(fp, "\nOutput saved to file.\n");
      fclose(fp);
    }
  }

  return 0;
}