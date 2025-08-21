//Falcon2-11B DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: cheerful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

//Function to flip the image
void flip(char* image)
{
    char temp;
    int n=strlen(image);
    for(int i=0;i<n;i++)
    {
        temp=image[i];
        image[i]=image[n-1-i];
        image[n-1-i]=temp;
    }
    printf("Flipped Image: %s\n",image);
}

//Function to change the brightness and contrast of the image
void change_brightness_contrast(char* image,float brightness,float contrast)
{
    int n=strlen(image);
    for(int i=0;i<n;i++)
    {
        image[i]=(char)(((int)image[i]-128)*brightness+128);
        if(image[i]>=127)
            image[i]=127;
        else if(image[i]<=0)
            image[i]=0;
    }

    for(int i=0;i<n;i++)
    {
        image[i]=(char)(image[i]*contrast+127);
        if(image[i]>=127)
            image[i]=127;
        else if(image[i]<=0)
            image[i]=0;
    }

    printf("Brightness and Contrast changed Image: %s\n",image);
}

int main()
{
    char image[100]="HELLO WORLD";
    printf("Original Image: %s\n",image);
    flip(image);
    printf("Flipped Image: %s\n",image);
    change_brightness_contrast(image,0.5,1.5);
    printf("Brightness and Contrast changed Image: %s\n",image);
    return 0;
}