//GPT-4o-mini DATASET v1.0 Category: Image Classification system ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#define MAX_PATH 256
#define IMAGE_SIZE 1024
#define NUM_CLASSES 3

// Define constants for classes
const char *classes[NUM_CLASSES] = {"Cats", "Dogs", "Birds"};

// Function to classify an image based on its file name
const char* classify_image(const char* image_path) {
    if (strstr(image_path, "cat")) {
        return classes[0];
    } else if (strstr(image_path, "dog")) {
        return classes[1];
    } else if (strstr(image_path, "bird")) {
        return classes[2];
    } else {
        return "Unknown";
    }
}

// Function to read images from a directory and classify them
void process_directory(const char* dir_path) {
    struct dirent *entry;
    DIR *dp = opendir(dir_path);
    
    if (dp == NULL) {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dp))) {
        if (entry->d_type == DT_REG) { // Regular file
            char image_path[MAX_PATH];
            snprintf(image_path, sizeof(image_path), "%s/%s", dir_path, entry->d_name);
            const char* result = classify_image(entry->d_name);
            printf("Image: %s classified as: %s\n", image_path, result);
        }
    }

    closedir(dp);
}

// Main function to create decentralized nodes
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <image_directory>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Show that multiple nodes could process images
    printf("Node Started: Processing images in directory: %s\n", argv[1]);
    
    // Process images in the given directory
    process_directory(argv[1]);

    // Simulation of decentralized processing by forking additional nodes
    for (int i = 1; i < 3; ++i) { // Simulate 2 additional nodes
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork");
            return EXIT_FAILURE;
        }
        if (pid == 0) { // Child process
            char node_dir[MAX_PATH];
            snprintf(node_dir, sizeof(node_dir), "%s/node_%d", argv[1], i);
            process_directory(node_dir);
            exit(EXIT_SUCCESS);
        }
    }

    // Wait for child processes to finish
    for (int i = 0; i < 2; ++i) {
        wait(NULL);
    }

    return EXIT_SUCCESS;
}