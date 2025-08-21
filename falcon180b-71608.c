//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: curious
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#define ROWS 30
#define COLS 70

int main()
{
    int i,j,k,l,m,n,o,p,q,r;
    int arr[ROWS][COLS];
    FILE *fp;
    fp=fopen("weather.dat","wb");
    if(fp==NULL)
    {
        printf("Error in opening file\n");
        exit(0);
    }
    srand(time(NULL));
    for(i=0;i<ROWS;i++)
    {
        for(j=0;j<COLS;j++)
        {
            arr[i][j]= rand()%2;
        }
    }
    for(k=0;k<ROWS;k++)
    {
        for(l=0;l<COLS;l++)
        {
            fprintf(fp,"%d ",arr[k][l]);
        }
        fprintf(fp,"\n");
    }
    fclose(fp);
    fp=fopen("weather.dat","rb");
    if(fp==NULL)
    {
        printf("Error in opening file\n");
        exit(0);
    }
    for(m=0;m<ROWS;m++)
    {
        for(n=0;n<COLS;n++)
        {
            fscanf(fp,"%d",&arr[m][n]);
        }
    }
    fclose(fp);
    for(o=0;o<ROWS;o++)
    {
        for(p=0;p<COLS;p++)
        {
            if(arr[o][p]==1)
            {
                printf("\033[1;31mX\033[0m ");
            }
            else
            {
                printf(" ");
            }
        }
        printf("\n");
    }
    return 0;
}