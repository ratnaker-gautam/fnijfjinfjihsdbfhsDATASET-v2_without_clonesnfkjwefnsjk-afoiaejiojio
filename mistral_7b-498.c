//MISTRAL-7B DATASET v1.0 Category: Pattern printing ; Style: romantic
#include <stdio.h>
#include <string.h>

#define HEIGHT 25
#define WIDTH 60

typedef struct {
    char name[20];
    int age;
} Person;

void printHeart(int size) {
    int i, j;

    for (i = 0; i < size; i++) {
        for (j = 0; j <= i; j++)
            printf("%c", '*');
        if (i != 0 && i != size - 1)
            printf("\n");
    }

    for (i = size - 1; i >= 0; i--) {
        for (j = 0; j <= i; j++)
            printf("%c", '*');
        if (i != 0)
            printf("\n");
    }
}

void printName(const char *name, int x, int y) {
    int i;

    for (i = 0; name[i] != '\0'; i++) {
        printf("%c ", name[i]);
        if ((i + x) % WIDTH == 0)
            printf("\n");
        else if ((i + x) % 5 == 0 && i != 0)
            printf(" ");
    }
}

int main() {
    Person lovers[2] = {{".", 30}, {"<3", 25}};
    int i, j;

    printHeart(HEIGHT);

    for (i = 0; i < 2; i++) {
        printf("\n%s\n", lovers[i].name);
        for (j = 0; j < lovers[i].age; j++)
            printf("*");
        printf("\n");
    }

    printHeart(HEIGHT);

    return 0;
}