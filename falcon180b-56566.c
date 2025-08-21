//Falcon-180B DATASET v1.0 Category: Data mining ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure for each data point
typedef struct {
    int id;
    char name[50];
    int age;
    float score;
} DataPoint;

// Function to compare two data points based on their scores
int compare(const void *a, const void *b) {
    DataPoint *p1 = (DataPoint *)a;
    DataPoint *p2 = (DataPoint *)b;
    
    if (p1->score > p2->score) {
        return 1;
    } else if (p1->score < p2->score) {
        return -1;
    } else {
        return 0;
    }
}

// Function to print the top N data points with the highest scores
void printTopN(DataPoint arr[], int n, int N) {
    qsort(arr, n, sizeof(DataPoint), compare); // Sort the array based on scores
    
    printf("Top %d data points with the highest scores:\n", N);
    for (int i = 0; i < N && i < n; i++) {
        printf("%d. %s (%d years old) - Score: %.2f\n", i+1, arr[i].name, arr[i].age, arr[i].score);
    }
}

int main() {
    // Sample data
    DataPoint data[] = {
        {1, "John Watson", 35, 90.5},
        {2, "Irene Adler", 28, 95.3},
        {3, "Mycroft Holmes", 42, 87.1},
        {4, "James Moriarty", 45, 92.7},
        {5, "Sherlock Holmes", 33, 98.9}
    };
    
    // Print the top 3 data points with the highest scores
    printTopN(data, 5, 3);
    
    return 0;
}