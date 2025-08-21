//GEMINI-pro DATASET v1.0 Category: Digital Watermarking ; Style: shape shifting
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <complex.h>

#define PI 3.14159265358979323846
#define EPS 1e-9

typedef struct
{
    int width;
    int height;
    double complex *data;
} Image;

Image *load_image(const char *filename)
{
    FILE *fp;
    Image *image;
    int i, j;

    fp = fopen(filename, "rb");
    if (fp == NULL)
    {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    fscanf(fp, "P5\n%d %d\n255\n", &image->width, &image->height);

    image->data = malloc(sizeof(double complex) * image->width * image->height);
    if (image->data == NULL)
    {
        fprintf(stderr, "Error allocating memory for image data\n");
        fclose(fp);
        return NULL;
    }

    for (i = 0; i < image->height; i++)
    {
        for (j = 0; j < image->width; j++)
        {
            unsigned char pixel;
            fscanf(fp, "%c", &pixel);
            image->data[i * image->width + j] = pixel / 255.0 + 0.0i;
        }
    }

    fclose(fp);

    return image;
}

void save_image(const char *filename, Image *image)
{
    FILE *fp;
    int i, j;

    fp = fopen(filename, "wb");
    if (fp == NULL)
    {
        fprintf(stderr, "Error opening file %s\n", filename);
        return;
    }

    fprintf(fp, "P5\n%d %d\n255\n", image->width, image->height);

    for (i = 0; i < image->height; i++)
    {
        for (j = 0; j < image->width; j++)
        {
            unsigned char pixel;
            pixel = (unsigned char)(255.0 * creal(image->data[i * image->width + j]));
            fprintf(fp, "%c", pixel);
        }
    }

    fclose(fp);
}

Image *embed_watermark(Image *image, const char *watermark)
{
    int i, j;
    double alpha = 0.1;
    double complex *watermark_data;
    int watermark_length;

    watermark_length = strlen(watermark);

    watermark_data = malloc(sizeof(double complex) * watermark_length);
    if (watermark_data == NULL)
    {
        fprintf(stderr, "Error allocating memory for watermark data\n");
        return NULL;
    }

    for (i = 0; i < watermark_length; i++)
    {
        watermark_data[i] = watermark[i] + 0.0i;
    }

    for (i = 0; i < image->height; i++)
    {
        for (j = 0; j < image->width; j++)
        {
            if (j < watermark_length)
            {
                image->data[i * image->width + j] += alpha * watermark_data[j];
            }
        }
    }

    free(watermark_data);

    return image;
}

char *extract_watermark(Image *image)
{
    int i, j;
    double alpha = 0.1;
    double complex *watermark_data;
    int watermark_length;
    char *watermark;

    watermark_length = image->width;

    watermark_data = malloc(sizeof(double complex) * watermark_length);
    if (watermark_data == NULL)
    {
        fprintf(stderr, "Error allocating memory for watermark data\n");
        return NULL;
    }

    for (i = 0; i < image->height; i++)
    {
        for (j = 0; j < image->width; j++)
        {
            if (j < watermark_length)
            {
                watermark_data[j] += alpha * image->data[i * image->width + j];
            }
        }
    }

    watermark = malloc(sizeof(char) * (watermark_length + 1));
    if (watermark == NULL)
    {
        fprintf(stderr, "Error allocating memory for watermark\n");
        free(watermark_data);
        return NULL;
    }

    for (i = 0; i < watermark_length; i++)
    {
        watermark[i] = (char)(creal(watermark_data[i]));
    }
    watermark[watermark_length] = '\0';

    free(watermark_data);

    return watermark;
}

int main(int argc, char *argv[])
{
    Image *image;
    char *watermark;

    if (argc != 4)
    {
        fprintf(stderr, "Usage: %s <image_file> <watermark> <output_file>\n", argv[0]);
        return 1;
    }

    image = load_image(argv[1]);
    if (image == NULL)
    {
        return 1;
    }

    watermark = embed_watermark(image, argv[2]);
    if (watermark == NULL)
    {
        return 1;
    }

    save_image(argv[3], image);

    printf("Watermark embedded in image successfully.\n");

    watermark = extract_watermark(image);
    if (watermark == NULL)
    {
        return 1;
    }

    printf("Watermark extracted from image successfully: %s\n", watermark);

    free(image->data);
    free(image);
    free(watermark);

    return 0;
}