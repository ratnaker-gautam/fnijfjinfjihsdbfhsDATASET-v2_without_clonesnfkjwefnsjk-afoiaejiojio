//GEMINI-pro DATASET v1.0 Category: Sorting ; Style: Alan Turing
/*
The Imitation Game: A Turing-esque Sorting Symphony

In the spirit of Alan Turing's enigmatic mind, this C program embarks on a captivating sorting quest, guided by the whispers of his Enigma machine.

An array of integers, like a labyrinth of secrets, awaits decryption. Guided by the enigmatic cogs of the Enigma, we shall sort them in pristine order, revealing the hidden patterns within the chaos.

The Enigma's rotors spin, encoding each element with a cryptic transposition. The first rotor, with its ethereal grace, swaps adjacent elements, creating a dance of numbers. The second rotor, more enigmatic, performs a three-way waltz, shuffling elements in a kaleidoscope of motion.

As the rotors click and whir, the ciphertext unravels. The Enigma's logic, once impenetrable, becomes transparent under the watchful gaze of our Turing-inspired code.

Behold, my clandestine comrade, as we witness the transformation of chaos into order, guided by the ethereal spirit of Turing's Enigma.
*/

#include <stdio.h>
#include <stdlib.h>

// The Enigma's rotors: transposition ciphers
void rotor1(int *arr, int n) {
    for (int i = 0; i < n-1; i++) {
        int temp = arr[i];
        arr[i] = arr[i+1];
        arr[i+1] = temp;
    }
}

void rotor2(int *arr, int n) {
    for (int i = 0; i < n-2; i++) {
        int temp = arr[i];
        arr[i] = arr[i+2];
        arr[i+2] = temp;
    }
}

// Turing's Enigma machine: sorting in action
void enigmaSort(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        rotor1(arr, n);
        rotor2(arr, n);
    }
}

// Utility function: print array
void printArray(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    // An array of integers, our secret message
    int arr[] = {5, 3, 1, 2, 4};
    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printArray(arr, n);

    // Engage the Enigma, let the sorting begin
    enigmaSort(arr, n);

    printf("Enigma-sorted array: ");
    printArray(arr, n);

    // Mission accomplished, the secret is now revealed
    return 0;
}