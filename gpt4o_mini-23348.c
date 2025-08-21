//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: Romeo and Juliet
#include <stdio.h>
#include <string.h>

typedef struct {
    char name[50];
    int age;
} Character;

void displayCharacters(Character characters[], int size) {
    printf("In fair Verona, where we lay our scene...\n");
    for (int i = 0; i < size; i++) {
        printf("Character: %s, Age: %d\n", characters[i].name, characters[i].age);
    }
}

void swap(Character *a, Character *b) {
    Character temp = *a;
    *a = *b;
    *b = temp;
}

void bubbleSortCharactersByName(Character characters[], int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (strcmp(characters[j].name, characters[j + 1].name) > 0) {
                swap(&characters[j], &characters[j + 1]);
            }
        }
    }
}

void insertionSortCharactersByAge(Character characters[], int size) {
    for (int i = 1; i < size; i++) {
        Character key = characters[i];
        int j = i - 1;
        while (j >= 0 && characters[j].age > key.age) {
            characters[j + 1] = characters[j];
            j--;
        }
        characters[j + 1] = key;
    }
}

int main() {
    Character characters[] = {
        {"Romeo", 20},
        {"Juliet", 17},
        {"Mercutio", 22},
        {"Tybalt", 24},
        {"Benvolio", 19}
    };

    int size = sizeof(characters) / sizeof(characters[0]);
    
    printf("Before sorting by name:\n");
    displayCharacters(characters, size);
    
    bubbleSortCharactersByName(characters, size);
    printf("\nAfter sorting by name:\n");
    displayCharacters(characters, size);

    // Making a new array to sort by age
    Character charactersByAge[] = {
        {"Romeo", 20},
        {"Juliet", 17},
        {"Mercutio", 22},
        {"Tybalt", 24},
        {"Benvolio", 19}
    };
    
    printf("\nBefore sorting by age:\n");
    displayCharacters(charactersByAge, size);

    insertionSortCharactersByAge(charactersByAge, size);
    printf("\nAfter sorting by age:\n");
    displayCharacters(charactersByAge, size);

    // A tender conclusion as we part
    printf("\nThus are the woes of Verona laid bare,\n");
    printf("With sorted names and ages to declare.\n");

    return 0;
}