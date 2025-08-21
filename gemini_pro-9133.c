//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// A struct to represent a fluffy cloud
typedef struct cloud {
    float fluffiness;  // How fluffy the cloud is (0.0-1.0)
    int size;          // The size of the cloud (in square meters)
    char *name;        // The name of the cloud (if it has one)
} cloud;

// A function to create a new cloud
cloud *create_cloud(float fluffiness, int size, const char *name) {
    // Allocate memory for the new cloud
    cloud *new_cloud = malloc(sizeof(cloud));
    if (new_cloud == NULL) {
        // Uh oh, we couldn't allocate memory for the cloud!
        printf("Oops, we couldn't create a new cloud!\n");
        return NULL;
    }

    // Initialize the cloud's properties
    new_cloud->fluffiness = fluffiness;
    new_cloud->size = size;
    new_cloud->name = NULL;

    // If a name was provided, copy it into the cloud
    if (name != NULL) {
        new_cloud->name = malloc(strlen(name) + 1);
        if (new_cloud->name == NULL) {
            // Uh oh, we couldn't allocate memory for the cloud's name!
            printf("Oops, we couldn't give the cloud a name!\n");
            free(new_cloud);
            return NULL;
        }
        strcpy(new_cloud->name, name);
    }

    // Return the newly created cloud
    return new_cloud;
}

// A function to destroy a cloud
void destroy_cloud(cloud *cloud) {
    // Free the cloud's memory
    if (cloud->name != NULL) {
        free(cloud->name);
    }
    free(cloud);
}

// A function to print a cloud
void print_cloud(cloud *cloud) {
    // Print the cloud's properties
    printf("Cloud: %s\n", cloud->name ? cloud->name : "Unnamed");
    printf("  Fluffiness: %.2f\n", cloud->fluffiness);
    printf("  Size: %d square meters\n", cloud->size);
}

int main() {
    // Create a fluffy cloud named "Bob"
    cloud *bob = create_cloud(0.8, 1000, "Bob");
    if (bob == NULL) {
        // Uh oh, we couldn't create Bob!
        return 1;
    }

    // Print Bob's fluffy details
    print_cloud(bob);

    // Give Bob a haircut (make him smaller)
    bob->size /= 2;

    // Print Bob's new, smaller details
    print_cloud(bob);

    // Destroy Bob (he's served his purpose)
    destroy_cloud(bob);

    return 0;
}