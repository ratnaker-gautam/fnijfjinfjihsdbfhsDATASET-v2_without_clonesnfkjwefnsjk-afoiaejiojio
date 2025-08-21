//GPT-4o-mini DATASET v1.0 Category: Pattern printing ; Style: shocked
#include <stdio.h>
#include <unistd.h>

void printShockedPattern(int size) {
    int i, j;

    // Upper part of the shocked face
    for (i = 0; i < size; i++) {
        for (j = 0; j < size - i; j++) {
            printf(" ");
        }
        for (j = 0; j < (2 * i + 1); j++) {
            printf("*");
        }
        printf("\n");
        usleep(200000); // Sleep for 0.2 seconds to create a pause
    }

    // Middle part of the shocked face (hyperextend moment)
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (j == size - 1 || j == 0) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
        usleep(200000);
    }

    // Lower part of the shocked face
    for (i = size - 1; i >= 0; i--) {
        for (j = 0; j < size - i; j++) {
            printf(" ");
        }
        for (j = 0; j < (2 * i + 1); j++) {
            printf("*");
        }
        printf("\n");
        usleep(200000);
    }

    // Final shocked expression with eyes
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (i == size / 2 && (j == size - 1 || j == 0)) {
                printf("*"); // Eyes
            } else {
                printf(" ");
            }
        }
        printf("\n");
        usleep(200000);
    }

    // Cheek expansion (last effect)
    for (i = 0; i < size; i++) {
        for (j = 0; j < 3 * (i + 1); j++) {
            printf("*");
        }
        printf("\n");
        usleep(500000); // Making the expansion slower
    }
}

int main() {
    int size;

    printf("Enter the size of the shocked pattern (1-10): ");
    scanf("%d", &size);

    // Validate input size
    if (size < 1 || size > 10) {
        printf("Size out of range! Please enter a valid size.\n");
        return 1;
    }

    printf("\nGenerating shocked pattern...\n\n");
    printShockedPattern(size);

    return 0;
}