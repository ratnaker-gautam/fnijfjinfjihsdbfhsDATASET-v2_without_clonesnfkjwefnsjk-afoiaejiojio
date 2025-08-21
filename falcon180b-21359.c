//Falcon-180B DATASET v1.0 Category: Text to ASCII art generator ; Style: brave
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 25

struct pixel{
    char character;
    int color;
};

void init_pixels(struct pixel pixels[]){
    for(int i=0;i<MAX_WIDTH*MAX_HEIGHT;i++){
        pixels[i].character=' ';
        pixels[i].color=0;
    }
}

void set_pixel(struct pixel pixels[],int x,int y,char c,int color){
    int index=(y*MAX_WIDTH)+x;
    pixels[index].character=c;
    pixels[index].color=color;
}

void print_pixels(struct pixel pixels[]){
    for(int i=0;i<MAX_WIDTH*MAX_HEIGHT;i++){
        printf("%c",pixels[i].character);
    }
}

int main(){
    struct pixel pixels[MAX_WIDTH*MAX_HEIGHT];
    init_pixels(pixels);

    int width,height;
    char filename[100];
    printf("Enter image filename: ");
    scanf("%s",filename);

    FILE* fp=fopen(filename,"r");
    if(fp==NULL){
        printf("Error: Could not open file\n");
        return 1;
    }

    fseek(fp,0,SEEK_END);
    int filesize=ftell(fp);
    rewind(fp);

    char* buffer=(char*)malloc(filesize+1);
    fread(buffer,filesize,1,fp);
    fclose(fp);

    int x=0,y=0;
    for(int i=0;i<filesize;i++){
        if(buffer[i]=='\n'){
            y++;
            x=0;
        }else{
            set_pixel(pixels,x,y,buffer[i],1);
            x++;
        }
    }

    print_pixels(pixels);

    return 0;
}