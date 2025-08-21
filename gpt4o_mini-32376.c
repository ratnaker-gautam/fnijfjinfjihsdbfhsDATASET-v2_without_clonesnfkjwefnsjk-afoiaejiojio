//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some funny image categories
#define CATS "Cats"
#define DOGS "Dogs"
#define POTATO "Potato"
#define UNKNOWN "Unknown"

// Simulate an image struct
typedef struct {
    char name[50];
    int width;
    int height;
    char *content; // Just for fun, suppose we have some 'content'
} Image;

// Function to classify the image
const char* classify_image(Image img) {
    if (strstr(img.content, "whiskers") != NULL) {
        return CATS;
    } else if (strstr(img.content, "bark") != NULL) {
        return DOGS;
    } else if (strstr(img.content, "fry") != NULL) {
        return POTATO;
    } else {
        return UNKNOWN;
    }
}

// Function to display the classification result
void display_result(const char *image_name, const char *category) {
    printf("Upon serious study, we have concluded that the image \"%s\" is: %s!\n", image_name, category);
}

// Function to simulate loading an image (where it gets its content from)
Image load_image(const char *image_name) {
    Image img;
    strcpy(img.name, image_name);

    // Randomly assigning width and height (totally non-sensical values)
    img.width = rand() % 1000 + 100;  // Some random width up to 1000
    img.height = rand() % 1000 + 100; // Some random height up to 1000

    // Let's fake some content based on the image name for humiliation
    if (strstr(img.name, "cat") != NULL) {
        img.content = "A fluffy tech-savvy cat with whiskers";
    } else if (strstr(img.name, "dog") != NULL) {
        img.content = "A courageous dog who barks at its own shadow";
    } else if (strstr(img.name, "potato") != NULL) {
        img.content = "A potato with dreams of being a french fry";
    } else {
        img.content = "An enigmatic photo that whispers 'Who am I?'";
    }
  
    return img;
}

// Main function where the magic happens
int main() {
    srand(time(NULL)); // Seed random number generator
    char image_names[][50] = {
        "cat_image.jpg",
        "dog_image.jpg",
        "potato_image.jpg",
        "unknown_item.jpg"
    };
    
    int num_images = sizeof(image_names) / sizeof(image_names[0]);
    
    printf("Welcome to the Silly Image Classification System!\n");
    printf("Loading images, or rather... faking it!\n");
    
    for (int i = 0; i < num_images; i++) {
        Image img = load_image(image_names[i]);
        const char *category = classify_image(img);
        display_result(img.name, category);
    }
    
    printf("Classification done! We hope you had a laugh.\n");
    return 0;
}