//GEMINI-pro DATASET v1.0 Category: Educational ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Define a struct to represent a happy face
typedef struct {
    char eyes[2];
    char nose;
    char mouth[2];
} HappyFace;

// Create a function to print a happy face
void print_happy_face(HappyFace face) {
    printf("%c%c\n", face.eyes[0], face.eyes[1]);
    printf(" %c\n", face.nose);
    printf("%c%c\n", face.mouth[0], face.mouth[1]);
}

// Create a function to generate a random happy face
HappyFace generate_happy_face() {
    HappyFace face;

    // Generate random eyes
    face.eyes[0] = rand() % 2 + 'o';
    face.eyes[1] = face.eyes[0];

    // Generate a random nose
    face.nose = rand() % 3 + '-';

    // Generate a random mouth
    face.mouth[0] = rand() % 2 + '(';
    face.mouth[1] = rand() % 2 + ')';

    return face;
}

// Create a function to print a bunch of happy faces
void print_happy_faces(int num_faces) {
    for (int i = 0; i < num_faces; i++) {
        HappyFace face = generate_happy_face();
        print_happy_face(face);
        printf("\n");
    }
}

int main() {
    // Print a bunch of happy faces
    print_happy_faces(10);

    return 0;
}