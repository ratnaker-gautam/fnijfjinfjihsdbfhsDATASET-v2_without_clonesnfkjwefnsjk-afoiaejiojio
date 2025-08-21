//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: authentic
#include <stdio.h>

int main() {
    // Print unique C Pattern
    for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 4; j++) {
            if (i == 0 || i == 4) {
                for (int k = 0; k < 4; k++) {
                    printf("* ");
                }
            } else if (i == 1 || i == 5) {
                for (int k = 0; k < 2; k++) {
                    printf("* ");
                }
                for (int l = 0; l < 2; l++) {
                    printf(" ");
                }
                for (int k = 0; k < 2; k++) {
                    printf("* ");
                }
            } else if (i == 2 || i == 6) {
                for (int k = 0; k < 4; k++) {
                    printf(" ");
                }
                for (int l = 0; l < 2; l++) {
                    printf("* ");
                }
                for (int k = 0; k < 2; k++) {
                    printf(" ");
                }
                for (int l = 0; l < 2; l++) {
                    printf("* ");
                }
                for (int k = 0; k < 2; k++) {
                    printf(" ");
                }
            } else if (i == 3 || i == 7) {
                for (int k = 0; k < 2; k++) {
                    printf("* ");
                }
                for (int l = 0; l < 2; l++) {
                    printf(" ");
                }
                for (int k = 0; k < 2; k++) {
                    printf("* ");
                }
                for (int l = 0; l < 2; l++) {
                    printf(" ");
                }
                for (int k = 0; k < 2; k++) {
                    printf("* ");
                }
            }
        }
        printf("\n");
    }

    return 0;
}