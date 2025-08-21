//Falcon2-11B DATASET v1.0 Category: Memory Game ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

// Function to shuffle an array
void shuffle(int arr[], int n) {
    int i, j, temp;
    
    for (i = n - 1; i > 0; i--) {
        j = rand() % (i + 1);
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

// Function to display the array
void display(int arr[], int n) {
    int i;
    
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Function to check if two arrays are equal
int check(int arr1[], int arr2[], int n) {
    int i;
    
    for (i = 0; i < n; i++) {
        if (arr1[i]!= arr2[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to check if two arrays are equal in a synchronous style
int synchronous_check(int arr1[], int arr2[], int n) {
    int i;
    
    for (i = 0; i < n; i++) {
        if (arr1[i]!= arr2[i]) {
            return 0;
        }
    }
    return 1;
}

// Function to play the memory game
void play_memory_game(int arr[], int n) {
    int i, j, score = 0;
    
    // Shuffle the array
    shuffle(arr, n);
    
    // Display the shuffled array
    display(arr, n);
    
    // Play the game
    for (i = 0; i < n; i++) {
        for (j = 0; j < n; j++) {
            // If the two arrays are equal, increment the score
            if (synchronous_check(arr, arr, n)) {
                score++;
            }
            // Display the array
            display(arr, n);
        }
    }
    
    // Print the final score
    printf("Score: %d\n", score);
}

int main() {
    int arr[] = {1, 2, 3, 4, 5};
    int n = sizeof(arr) / sizeof(arr[0]);
    
    // Play the memory game
    play_memory_game(arr, n);
    
    return 0;
}