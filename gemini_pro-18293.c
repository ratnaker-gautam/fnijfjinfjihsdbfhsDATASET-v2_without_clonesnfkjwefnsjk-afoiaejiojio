//GEMINI-pro DATASET v1.0 Category: Stock market tracker ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#define W(i) {printf("%f ",i);}
#define W2(i,j) {printf("%d\t%d\t%f\n",i,j,stocks[i][j]);}
#define R(i) {scanf("%f",stocks[i]);}

enum STOC { BUY, SELL };
enum ASC { ASC, DEC };

int main()
{
    int n, m, i, j, k;
    float stocks[100][100] = {0};
    float avg[100]={0}, sum = 0, avg_day[100] = { 0 };
    float max, min;
    int max_i,max_j,min_i,min_j;

    printf("Enter the number of stocks and days: ");
    scanf("%d\t%d", &n, &m);

    printf("Enter the stock prices for each day:\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            R(i);
            sum += stocks[i][j];
        }
        avg[i]=sum/m;
        sum=0;
    }
    for(i=0;i<m;i++)
    {
        for(j=0;j<n;j++)
        {
            avg_day[i]+=stocks[j][i];
        }
        avg_day[i]/=n;
    }

    printf("Enter the day and stock number for which you want to find the price:\n");
    scanf("%d\t%d", &i, &j);
    printf("The price of the stock is: %f\n", stocks[i][j]);


    printf("Enter the day for which you want to find the maximum and minimum stock prices:\n");
    scanf("%d", &k);
    max = stocks[0][k];
    min = stocks[0][k];
    for (i = 0; i < n; i++)
    {
        if (stocks[i][k] > max)
        {
            max = stocks[i][k];
            max_i=i;
            max_j=k;
        }
        if (stocks[i][k] < min)
        {
            min = stocks[i][k];
            min_i=i;
            min_j=k;
        }
    }
    printf("The maximum stock price on day %d is: %f at stock %d\n", k, max,max_i);
    printf("The minimum stock price on day %d is: %f at stock %d\n", k, min,min_i);

    printf("Enter the stock number for which you want to find the average price:\n");
    scanf("%d", &i);
    sum = 0;
    for (j = 0; j < m; j++)
    {
        sum += stocks[i][j];
    }
    printf("The average price of the stock is: %f\n", sum / m);

    printf("Enter the day for which you want to find the average stock price:\n");
    scanf("%d", &k);
    sum = 0;
    for (i = 0; i < n; i++)
    {
        sum += stocks[i][k];
    }
    printf("The average stock price on day %d is: %f\n", k, sum / n);


    printf("\nTable of stock prices:\n");
    printf("Stock\tDay\tPrice\n");
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < m; j++)
        {
            W2(i,j);
        }
    }
    
    return 0;
}