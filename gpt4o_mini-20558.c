//GPT-4o-mini DATASET v1.0 Category: Image Editor ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 10
#define HEIGHT 10
#define MAX_NAME_LENGTH 50

void display_image(char image[HEIGHT][WIDTH]) {
    printf("\nCurrent Image:\n");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c ", image[i][j]);
        }
        printf("\n");
    }
}

void invert_colors(char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (image[i][j] == ' ') ? '#' : ' ';
        }
    }
}

void rotate_image(char image[HEIGHT][WIDTH]) {
    char temp[HEIGHT][WIDTH];
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            temp[j][HEIGHT - 1 - i] = image[i][j];
        }
    }
    memcpy(image, temp, sizeof(temp));
}

void save_image(char image[HEIGHT][WIDTH], const char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error opening file for saving.\n");
        return;
    }
    for (int i = 0; i < HEIGHT; i++) {
        fwrite(image[i], sizeof(char), WIDTH, file);
        fprintf(file, "\n");
    }
    fclose(file);
    printf("Image saved to %s\n", filename);
}

void generate_sample_image(char image[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            image[i][j] = (rand() % 2) ? '#' : ' ';
        }
    }
}

int main() {
    char image[HEIGHT][WIDTH];
    int choice;
    char filename[MAX_NAME_LENGTH];

    srand(time(NULL));
    generate_sample_image(image);

    do {
        printf("\n--- Retro Image Editor ---\n");
        printf("1. Display Image\n");
        printf("2. Invert Colors\n");
        printf("3. Rotate Image\n");
        printf("4. Save Image\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                display_image(image);
                break;
            case 2:
                invert_colors(image);
                printf("Colors inverted!\n");
                break;
            case 3:
                rotate_image(image);
                printf("Image rotated!\n");
                break;
            case 4:
                printf("Enter filename to save: ");
                scanf("%s", filename);
                save_image(image, filename);
                break;
            case 5:
                printf("Exiting the editor...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 5);

    return 0;
}