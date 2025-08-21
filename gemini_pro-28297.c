//GEMINI-pro DATASET v1.0 Category: Basic Image Processing: Simple tasks like flipping an image, changing brightness/contrast ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <getopt.h>
#include <stdbool.h>

struct image {
	uint8_t *data;
	int width;
	int height;
	int channels;
};

struct image *read_image(const char *filename) {
	FILE *fp = fopen(filename, "rb");
	if (!fp) {
		fprintf(stderr, "Error opening file %s\n", filename);
		return NULL;
	}

	struct image *image = calloc(1, sizeof(struct image));
	if (!image) {
		fprintf(stderr, "Error allocating memory for image\n");
		fclose(fp);
		return NULL;
	}

	fseek(fp, 2, SEEK_SET);
	fread(&image->width, 4, 1, fp);
	fread(&image->height, 4, 1, fp);
	fread(&image->channels, 4, 1, fp);

	image->data = calloc(image->width * image->height * image->channels, sizeof(uint8_t));
	if (!image->data) {
		fprintf(stderr, "Error allocating memory for image data\n");
		free(image);
		fclose(fp);
		return NULL;
	}

	fread(image->data, image->width * image->height * image->channels, 1, fp);

	fclose(fp);

	return image;
}

void write_image(const struct image *image, const char *filename) {
	FILE *fp = fopen(filename, "wb");
	if (!fp) {
		fprintf(stderr, "Error opening file %s\n", filename);
		return;
	}

	fwrite("\x42\x4D", 2, 1, fp);
	fwrite(&image->width, 4, 1, fp);
	fwrite(&image->height, 4, 1, fp);
	fwrite(&image->channels, 4, 1, fp);

	fwrite(image->data, image->width * image->height * image->channels, 1, fp);

	fclose(fp);
}

void flip_image(struct image *image) {
	for (int i = 0; i < image->height / 2; i++) {
		for (int j = 0; j < image->width; j++) {
			for (int k = 0; k < image->channels; k++) {
				uint8_t tmp = image->data[i * image->width * image->channels + j * image->channels + k];
				image->data[i * image->width * image->channels + j * image->channels + k] = image->data[(image->height - i - 1) * image->width * image->channels + j * image->channels + k];
				image->data[(image->height - i - 1) * image->width * image->channels + j * image->channels + k] = tmp;
			}
		}
	}
}

void adjust_brightness(struct image *image, double brightness) {
	for (int i = 0; i < image->height; i++) {
		for (int j = 0; j < image->width; j++) {
			for (int k = 0; k < image->channels; k++) {
				int value = image->data[i * image->width * image->channels + j * image->channels + k] + (brightness * 255);
				if (value < 0) value = 0;
				if (value > 255) value = 255;
				image->data[i * image->width * image->channels + j * image->channels + k] = value;
			}
		}
	}
}

void adjust_contrast(struct image *image, double contrast) {
	double factor = (259 * (contrast + 255)) / (255 * (259 - contrast));
	for (int i = 0; i < image->height; i++) {
		for (int j = 0; j < image->width; j++) {
			for (int k = 0; k < image->channels; k++) {
				int value = ceil(factor * (image->data[i * image->width * image->channels + j * image->channels + k] - 128) + 128);
				if (value < 0) value = 0;
				if (value > 255) value = 255;
				image->data[i * image->width * image->channels + j * image->channels + k] = value;
			}
		}
	}
}

void print_usage(char *argv[]) {
	printf("Usage: %s [options] <input file> <output file>\n", argv[0]);
	printf("Options:\n");
	printf("  -f, --flip              Flip the image vertically\n");
	printf("  -b, --brightness=<value> Adjust the brightness of the image\n");
	printf("  -c, --contrast=<value>  Adjust the contrast of the image\n");
	printf("  -h, --help              Print this help message and exit\n");
}

int main(int argc, char *argv[]) {
	bool flip = false;
	double brightness = 0.0;
	double contrast = 0.0;

	int opt;
	while ((opt = getopt(argc, argv, "f:b:c:h")) != -1) {
		switch (opt) {
			case 'f':
				flip = true;
				break;
			case 'b':
				brightness = atof(optarg);
				break;
			case 'c':
				contrast = atof(optarg);
				break;
			case 'h':
				print_usage(argv);
				return 0;
			default:
				fprintf(stderr, "Unknown option %c\n", opt);
				print_usage(argv);
				return 1;
		}
	}

	if (argc - optind != 2) {
		fprintf(stderr, "Error: incorrect number of arguments\n");
		print_usage(argv);
		return 1;
	}

	struct image *image = read_image(argv[optind]);
	if (!image) {
		return 1;
	}

	if (flip) flip_image(image);
	if (brightness != 0.0) adjust_brightness(image, brightness);
	if (contrast != 0.0) adjust_contrast(image, contrast);

	write_image(image, argv[optind + 1]);

	free(image->data);
	free(image);

	return 0;
}