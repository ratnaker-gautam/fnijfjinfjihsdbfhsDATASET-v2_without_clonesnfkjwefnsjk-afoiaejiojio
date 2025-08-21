//Falcon-180B DATASET v1.0 Category: Image to ASCII art converter ; Style: accurate
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>

#define MAX_WIDTH 100
#define MAX_HEIGHT 100
#define NUM_COLORS 256

struct pixel{
    int x,y;
    int r,g,b;
};

struct image{
    int width,height;
    struct pixel *pixels;
};

struct image *load_image(char *filename){
    FILE *fp;
    int width,height;
    struct image *img;

    fp=fopen(filename,"rb");

    fseek(fp,0,SEEK_SET);
    fread(&width,4,1,fp);
    fread(&height,4,1,fp);

    img=malloc(sizeof(struct image));
    img->width=width;
    img->height=height;
    img->pixels=malloc(sizeof(struct pixel)*width*height);

    for(int i=0;i<width*height;i++){
        img->pixels[i].x=i%width;
        img->pixels[i].y=i/width;
        fread(&(img->pixels[i].r),1,1,fp);
        fread(&(img->pixels[i].g),1,1,fp);
        fread(&(img->pixels[i].b),1,1,fp);
    }

    fclose(fp);

    return img;
}

void save_ascii_art(struct image *img,char *filename){
    FILE *fp;
    int i,j;

    fp=fopen(filename,"w");

    for(i=0;i<img->height;i++){
        for(j=0;j<img->width;j++){
            struct pixel p=img->pixels[i*img->width+j];

            int r=(int)round((double)p.r/255*NUM_COLORS);
            int g=(int)round((double)p.g/255*NUM_COLORS);
            int b=(int)round((double)p.b/255*NUM_COLORS);

            switch(r){
                case 0:
                    fprintf(fp," ");
                    break;
                case 1:
                    fprintf(fp,".");
                    break;
                default:
                    fprintf(fp,"%c",(char)('A'+r-1));
            }
        }
        fprintf(fp,"\n");
    }

    fclose(fp);
}

int main(){
    struct image *img;

    img=load_image("input.bmp");

    save_ascii_art(img,"output.txt");

    free(img->pixels);
    free(img);

    return 0;
}