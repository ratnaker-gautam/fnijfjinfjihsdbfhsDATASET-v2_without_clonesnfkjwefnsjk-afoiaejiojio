//GEMINI-pro DATASET v1.0 Category: Image Editor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct pixel {
	unsigned char r, g, b;
};

struct image {
	int width, height;
	struct pixel **data;
};

struct image *new_image(int width, int height)
{
	struct image *img = malloc(sizeof(struct image));
	if (!img)
		return NULL;
	img->width = width;
	img->height = height;
	img->data = malloc(sizeof(struct pixel *) * height);
	if (!img->data) {
		free(img);
		return NULL;
	}
	for (int i = 0; i < height; i++) {
		img->data[i] = malloc(sizeof(struct pixel) * width);
		if (!img->data[i]) {
			for (int j = 0; j < i; j++)
				free(img->data[j]);
			free(img->data);
			free(img);
			return NULL;
		}
	}
	return img;
}

void free_image(struct image *img)
{
	for (int i = 0; i < img->height; i++)
		free(img->data[i]);
	free(img->data);
	free(img);
}

int load_image(struct image *img, const char *filename)
{
	FILE *fp = fopen(filename, "rb");
	if (!fp)
		return -1;
	fread(&img->width, sizeof(int), 1, fp);
	fread(&img->height, sizeof(int), 1, fp);
	for (int i = 0; i < img->height; i++)
		fread(img->data[i], sizeof(struct pixel), img->width, fp);
	fclose(fp);
	return 0;
}

int save_image(struct image *img, const char *filename)
{
	FILE *fp = fopen(filename, "wb");
	if (!fp)
		return -1;
	fwrite(&img->width, sizeof(int), 1, fp);
	fwrite(&img->height, sizeof(int), 1, fp);
	for (int i = 0; i < img->height; i++)
		fwrite(img->data[i], sizeof(struct pixel), img->width, fp);
	fclose(fp);
	return 0;
}

void print_image(struct image *img)
{
	for (int i = 0; i < img->height; i++) {
		for (int j = 0; j < img->width; j++)
			printf("(%d, %d, %d) ", img->data[i][j].r, img->data[i][j].g, img->data[i][j].b);
		printf("\n");
	}
}

int main()
{
	struct image *img = new_image(100, 100);
	if (!img) {
		printf("Failed to create image.\n");
		return 1;
	}

	for (int i = 0; i < img->height; i++)
		for (int j = 0; j < img->width; j++) {
			img->data[i][j].r = i;
			img->data[i][j].g = j;
			img->data[i][j].b = i + j;
		}

	print_image(img);

	if (save_image(img, "image.bmp") != 0) {
		printf("Failed to save image.\n");
		free_image(img);
		return 1;
	}

	free_image(img);

	return 0;
}