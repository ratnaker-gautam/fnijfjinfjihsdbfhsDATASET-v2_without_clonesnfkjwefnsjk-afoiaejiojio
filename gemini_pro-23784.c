//GEMINI-pro DATASET v1.0 Category: Disk space analyzer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    long int size;
} file_info;

int compare_file_info(const void *a, const void *b) {
    file_info *fa = (file_info *)a;
    file_info *fb = (file_info *)b;
    return fb->size - fa->size;
}

int main() {
    // Watson, fetch me the directory listing!
    FILE *dir = popen("dir /b /s", "r");
    if (dir == NULL) {
        printf("Elementary, my dear Watson! I cannot open the directory listing.\n");
        return EXIT_FAILURE;
    }

    // Initialize the casebook with ample space for potential suspects
    int num_files = 100;
    file_info *casebook = malloc(sizeof(file_info) * num_files);
    if (casebook == NULL) {
        printf("My dear Watson, we are out of memory! I cannot continue the investigation.\n");
        pclose(dir);
        return EXIT_FAILURE;
    }

    // Watson, assist me in gathering the evidence
    int i = 0;
    char line[256];
    while (fgets(line, sizeof(line), dir) != NULL) {
        // Parse the file name and size
        char *name = strtok(line, " ");
        char *size = strtok(NULL, " ");
        if (name == NULL || size == NULL) {
            continue;
        }

        // Record the evidence in the casebook
        casebook[i].name = strdup(name);
        casebook[i].size = atol(size);
        i++;

        // Expand the casebook if necessary
        if (i >= num_files) {
            num_files *= 2;
            casebook = realloc(casebook, sizeof(file_info) * num_files);
            if (casebook == NULL) {
                printf("My dear Watson, we have run out of memory! I cannot continue.\n");
                pclose(dir);
                return EXIT_FAILURE;
            }
        }
    }

    // Close the directory listing
    pclose(dir);

    // Watson, sort the suspects by size
    qsort(casebook, i, sizeof(file_info), compare_file_info);

    // Present the findings to the esteemed client
    printf("My dear client, here are the largest files on your system:\n");
    for (int j = 0; j < i; j++) {
        printf("%s: %ld bytes\n", casebook[j].name, casebook[j].size);
    }

    // Watson, dispose of the evidence
    for (int k = 0; k < i; k++) {
        free(casebook[k].name);
    }
    free(casebook);

    return EXIT_SUCCESS;
}