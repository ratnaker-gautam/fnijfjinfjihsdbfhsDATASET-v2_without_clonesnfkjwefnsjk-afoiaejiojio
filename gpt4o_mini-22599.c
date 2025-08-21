//GPT-4o-mini DATASET v1.0 Category: Game ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUMBERS 100
#define MAX_TRIES 10

void init_array(int *array, int size);
void print_array(const int *array, int size);
int find_max(const int *array, int size);
int user_guess(int attempts);
void merge_sort(int *array, int left, int right);
void merge(int *array, int left, int middle, int right);

int main() {
    srand(time(NULL)); // Seed the random number generator

    int numbers[MAX_NUMBERS];
    init_array(numbers, MAX_NUMBERS);

    printf("Generated Numbers: \n");
    print_array(numbers, MAX_NUMBERS);
    
    int max_value = find_max(numbers, MAX_NUMBERS);
    printf("The maximum value in the array is: %d\n", max_value);

    int user_number = user_guess(MAX_TRIES);

    if (user_number == max_value) {
        printf("Congratulations! You guessed the maximum number!\n");
    } else {
        printf("Oops! The maximum number was %d. Better luck next time!\n", max_value);
    }

    printf("\nSorting the array using Merge Sort...\n");
    merge_sort(numbers, 0, MAX_NUMBERS - 1);
    
    printf("Sorted Numbers: \n");
    print_array(numbers, MAX_NUMBERS);
    
    return 0;
}

void init_array(int *array, int size) {
    for(int i = 0; i < size; i++) {
        array[i] = rand() % 1000; // Random numbers between 0 and 999
    }
}

void print_array(const int *array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");
}

int find_max(const int *array, int size) {
    int max_value = array[0];
    for(int i = 1; i < size; i++) {
        if(array[i] > max_value) {
            max_value = array[i];
        }
    }
    return max_value;
}

int user_guess(int attempts) {
    int guess = 0;
    printf("You have %d attempts to guess the maximum number!\n", attempts);
    
    for(int i = 0; i < attempts; i++) {
        printf("Attempt %d: Enter your guess: ", i + 1);
        scanf("%d", &guess);
        
        if(guess < 0 || guess > 999) {
            printf("Invalid input! Please guess a number between 0 and 999.\n");
            i--; // Do not count invalid attempt
        } else {
            return guess; // Return the valid guess
        }
    }
    printf("No more attempts left. Let's see if you guessed correctly!\n");
    return guess; // Return the last also
}

void merge_sort(int *array, int left, int right) {
    if(left < right) {
        int middle = left + (right - left) / 2;

        merge_sort(array, left, middle);
        merge_sort(array, middle + 1, right);
        merge(array, left, middle, right);
    }
}

void merge(int *array, int left, int middle, int right) {
    int i, j, k;
    int n1 = middle - left + 1;
    int n2 = right - middle;

    int *left_array = malloc(n1 * sizeof(int));
    int *right_array = malloc(n2 * sizeof(int));

    for(i = 0; i < n1; i++)
        left_array[i] = array[left + i];
    for(j = 0; j < n2; j++)
        right_array[j] = array[middle + 1 + j];

    i = 0; 
    j = 0; 
    k = left; 

    while(i < n1 && j < n2) {
        if(left_array[i] <= right_array[j]) {
            array[k] = left_array[i];
            i++;
        } else {
            array[k] = right_array[j];
            j++;
        }
        k++;
    }

    while(i < n1) {
        array[k] = left_array[i];
        i++;
        k++;
    }

    while(j < n2) {
        array[k] = right_array[j];
        j++;
        k++;
    }

    free(left_array);
    free(right_array);
}