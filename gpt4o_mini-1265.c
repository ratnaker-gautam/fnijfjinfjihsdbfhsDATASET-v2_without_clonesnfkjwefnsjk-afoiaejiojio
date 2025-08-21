//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_IMAGES 10
#define MAX_FILENAME 100

typedef struct {
    char filename[MAX_FILENAME];
    int width;
    int height;
} Image;

typedef struct {
    Image images[MAX_IMAGES];
    int count;
} ImageGallery;

void addImage(ImageGallery *gallery, const char *filename, int width, int height) {
    if (gallery->count < MAX_IMAGES) {
        strncpy(gallery->images[gallery->count].filename, filename, MAX_FILENAME);
        gallery->images[gallery->count].width = width;
        gallery->images[gallery->count].height = height;
        gallery->count++;
        printf("Image '%s' added to the gallery! Size: %dx%d\n", filename, width, height);
    } else {
        printf("Gallery is full! No more images can be added, unless you remove one! (But please don’t remove my favorite one!)\n");
    }
}

void listImages(const ImageGallery *gallery) {
    if (gallery->count == 0) {
        printf("The gallery is currently empty. It’s like a black hole of creativity!\n");
    } else {
        printf("Listing all images in the gallery:\n");
        for (int i = 0; i < gallery->count; i++) {
            printf("%d. %s (%dx%d)\n", i + 1, gallery->images[i].filename, gallery->images[i].width, gallery->images[i].height);
        }
    }
}

void deleteImage(ImageGallery *gallery, int index) {
    if (index < 0 || index >= gallery->count) {
        printf("Oh no! That index is out of bounds like a cat on a sugar rush!\n");
        return;
    }
    printf("Deleting image %s from the gallery... Bye-bye!\n", gallery->images[index].filename);
    for (int i = index; i < gallery->count - 1; i++) {
        gallery->images[i] = gallery->images[i + 1]; 
    }
    gallery->count--;
    printf("Image deleted successfully! Now the gallery has %d images.\n", gallery->count);
}

void resizeImage(Image *img, int newWidth, int newHeight) {
    img->width = newWidth;
    img->height = newHeight;
    printf("Image '%s' has been resized to %dx%d. Now it can finally fit in the frame!\n", img->filename, newWidth, newHeight);
}

void compressImage(Image *img) {
    printf("Image '%s' is getting compressed. It’s like trying to fit a ten-pound burrito into a five-pound bag!\n", img->filename);
}

void applyFunnyFilter(Image *img) {
    printf("Applying funny filter to '%s'... Expect some unexpected silliness!\n", img->filename);
}

int main() {
    ImageGallery gallery = {.count = 0};

    addImage(&gallery, "cat.png", 640, 480);
    addImage(&gallery, "dog.jpg", 800, 600);
    addImage(&gallery, "fish.bmp", 300, 200);

    listImages(&gallery);

    resizeImage(&gallery.images[1], 1024, 768);
    compressImage(&gallery.images[0]);
    applyFunnyFilter(&gallery.images[2]);

    deleteImage(&gallery, 1);
    listImages(&gallery);

    return 0;
}