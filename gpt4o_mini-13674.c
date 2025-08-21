//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int age;
} Character;

void quicksort(Character arr[], int low, int high);
int partition(Character arr[], int low, int high);
void swap(Character *a, Character *b);
void printCharacters(Character arr[], int size);

int main() {
    Character characters[MAX];
    int count = 0;
    char buffer[NAME_LENGTH];
    
    printf("Gathering the remarkable characters of the great detective Sherlock Holmes...\n");

    // Sample input: Adding the characters and their respective ages
    strcpy(characters[count].name, "Sherlock Holmes");
    characters[count++].age = 40;
    
    strcpy(characters[count].name, "Dr. John Watson");
    characters[count++].age = 39;
    
    strcpy(characters[count].name, "Irene Adler");
    characters[count++].age = 29;

    strcpy(characters[count].name, "Professor Moriarty");
    characters[count++].age = 45;

    strcpy(characters[count].name, "Inspector Lestrade");
    characters[count++].age = 50;

    printf("\nUnsorted characters:\n");
    printCharacters(characters, count);

    quicksort(characters, 0, count - 1);

    printf("\nSorted characters by age:\n");
    printCharacters(characters, count);

    return 0;
}

// Function to perform Quick Sort
void quicksort(Character arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quicksort(arr, low, pi - 1);
        quicksort(arr, pi + 1, high);
    }
}

// Function to partition the array
int partition(Character arr[], int low, int high) {
    int pivot = arr[high].age; 
    int i = (low - 1); 

    for (int j = low; j < high; j++) {
        if (arr[j].age < pivot) {
            i++; 
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Function to swap two elements
void swap(Character *a, Character *b) {
    Character temp = *a;
    *a = *b;
    *b = temp;
}

// Function to print the array of Characters
void printCharacters(Character arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("Name: %-20s Age: %d\n", arr[i].name, arr[i].age);
    }
}