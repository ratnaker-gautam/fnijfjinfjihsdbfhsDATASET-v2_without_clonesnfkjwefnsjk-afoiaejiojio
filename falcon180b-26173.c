//Falcon-180B DATASET v1.0 Category: Digital Watermarking ; Style: synchronous
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<time.h>

int main()
{
    int i,j,k,l,m,n,count=0;
    int width,height,gray,x,y,z;
    int watermark[10][10];
    int image[100][100];
    FILE *fp;
    time_t t;
    struct tm *tm;
    char filename[20];
    
    srand(time(NULL));
    for(i=0;i<10;i++)
    {
        for(j=0;j<10;j++)
        {
            watermark[i][j]=rand()%256;
        }
    }
    
    printf("Enter the width of the image: ");
    scanf("%d",&width);
    printf("Enter the height of the image: ");
    scanf("%d",&height);
    
    printf("Enter the value of the watermark: ");
    scanf("%d",&gray);
    
    fp=fopen("image.bmp","wb");
    
    for(i=0;i<height;i++)
    {
        for(j=0;j<width;j++)
        {
            image[i][j]=rand()%256;
        }
    }
    
    for(i=0;i<10;i++)
    {
        for(j=0;j<10;j++)
        {
            x=i*width/5;
            y=j*height/5;
            for(k=0;k<10;k++)
            {
                for(l=0;l<10;l++)
                {
                    if((i-k)>=0 && (i-k)<height && (j-l)>=0 && (j-l)<width)
                    {
                        image[i-k][j-l]=(image[i-k][j-l]+watermark[k][l])%256;
                    }
                }
            }
        }
    }
    
    for(i=0;i<height;i++)
    {
        for(j=0;j<width;j++)
        {
            if(image[i][j]<gray)
            {
                image[i][j]=0;
            }
            else
            {
                image[i][j]=255;
            }
        }
    }
    
    for(i=0;i<height;i++)
    {
        for(j=0;j<width;j++)
        {
            fprintf(fp,"%c",image[i][j]);
        }
    }
    
    fclose(fp);
    
    printf("Watermarking completed successfully!");
    return 0;
}