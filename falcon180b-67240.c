//Falcon-180B DATASET v1.0 Category: Digital signal processing ; Style: random
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<math.h>
#include<complex.h>

void DFT(double x[], int n, int isinverse);

int main()
{
  int n,i;
  double x[100];
  int choice;

  printf("Enter the number of elements in the signal: ");
  scanf("%d",&n);

  printf("Enter the signal elements:\n");
  for(i=0;i<n;i++)
  {
    scanf("%lf",&x[i]);
  }

  printf("Enter 1 for forward DFT and 2 for inverse DFT: ");
  scanf("%d",&choice);

  if(choice==1)
  {
    DFT(x,n,0);
  }
  else if(choice==2)
  {
    DFT(x,n,1);
  }
  else
  {
    printf("Invalid choice!");
  }

  return 0;
}

void DFT(double x[], int n, int isinverse)
{
  int i,j,k;
  double w,theta;
  double X[100];

  if(isinverse==0)
  {
    for(i=0;i<n;i++)
    {
      X[i]=0;
      for(j=0;j<n;j++)
      {
        theta=2*M_PI*j*i/n;
        w=cos(theta)+sin(theta)*1i;
        X[i]+=x[j]*w;
      }
    }
  }
  else
  {
    for(i=0;i<n;i++)
    {
      X[i]=0;
      for(j=0;j<n;j++)
      {
        theta=2*M_PI*j*i/n;
        w=cos(theta)-sin(theta)*1i;
        X[i]+=x[j]*w;
      }
    }
  }

  for(i=0;i<n;i++)
  {
    x[i]=X[i];
  }
}