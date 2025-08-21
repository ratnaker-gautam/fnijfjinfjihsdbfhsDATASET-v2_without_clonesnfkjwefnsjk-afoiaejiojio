//GPT-4o-mini DATASET v1.0 Category: Sorting ; Style: romantic
#include <stdio.h>
#include <string.h>

#define MAX_FLOWERS 100
#define MAX_LENGTH 50

void sortFlowers(char flowers[][MAX_LENGTH], int count) {
    char temp[MAX_LENGTH];
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (strcmp(flowers[j], flowers[j + 1]) > 0) {
                // Swap the flowers
                strcpy(temp, flowers[j]);
                strcpy(flowers[j], flowers[j + 1]);
                strcpy(flowers[j + 1], temp);
            }
        }
    }
}

void printFlowers(char flowers[][MAX_LENGTH], int count) {
    printf("The beautiful flowers of our love, sorted by their enchanting names:\n");
    for (int i = 0; i < count; i++) {
        printf("%s\n", flowers[i]);
    }
}

int main() {
    char flowers[MAX_FLOWERS][MAX_LENGTH];
    int count = 0;

    // A love story unfolds with these flowers
    printf("Enter the names of your favorite flowers, one by one.\n");
    printf("Type 'end' when you are done:\n");

    while (1) {
        printf("Enter flower name: ");
        fgets(flowers[count], MAX_LENGTH, stdin);
        
        // Remove newline character from the input
        flowers[count][strcspn(flowers[count], "\n")] = 0;

        if (strcmp(flowers[count], "end") == 0) {
            break;
        }
        
        count++;
        
        if (count >= MAX_FLOWERS) {
            printf("Maximum number of flowers reached!\n");
            break;
        }
    }

    // Sorting the flowers
    sortFlowers(flowers, count);
    
    // Printing the sorted list
    printFlowers(flowers, count);

    // A final touch of romance
    printf("\nIn the garden of our hearts, these flowers bloom eternally.\n");
    
    return 0;
}