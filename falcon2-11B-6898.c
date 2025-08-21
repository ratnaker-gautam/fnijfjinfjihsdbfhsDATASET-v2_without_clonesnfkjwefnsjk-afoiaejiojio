//Falcon2-11B DATASET v1.0 Category: Pattern printing ; Style: shocked
#include <stdio.h>
#include <string.h>

void print_face() {
    int smile_width = 2;
    int mouth_width = 5;
    int eye_width = 2;
    int space_width = 3;

    for (int i = 0; i < smile_width; i++) {
        printf("=");
    }

    for (int i = 0; i < mouth_width; i++) {
        printf(" ");
    }

    printf(":");

    for (int i = 0; i < smile_width; i++) {
        printf("=");
    }

    printf("\n");

    for (int i = 0; i < eye_width; i++) {
        printf(".");
    }

    printf("\n");

    for (int i = 0; i < eye_width; i++) {
        printf(".");
    }

    printf("\n");

    for (int i = 0; i < smile_width; i++) {
        printf("=");
    }

    printf("\n");

    for (int i = 0; i < mouth_width; i++) {
        printf(" ");
    }

    printf(":");

    for (int i = 0; i < smile_width; i++) {
        printf("=");
    }

    printf("\n");
}

void print_bubble() {
    int bubble_width = 10;
    int space_width = 3;

    for (int i = 0; i < bubble_width; i++) {
        printf("=");
    }

    for (int i = 0; i < bubble_width; i++) {
        printf("=");
    }

    printf("\n");

    for (int i = 0; i < space_width; i++) {
        printf(" ");
    }

    printf("I am shocked!");

    for (int i = 0; i < space_width; i++) {
        printf(" ");
    }

    printf("\n");
}

int main() {
    print_face();
    print_bubble();

    return 0;
}