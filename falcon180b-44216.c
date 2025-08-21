//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_SIZE 10000

int main() {
    char *arr[MAX_SIZE];
    int size = 0;
    int total_size = 0;
    double percentage = 0.0;

    printf("Welcome to the RAM usage monitor!\n");
    printf("Press any key to start monitoring...\n");
    getchar();

    while (true) {
        total_size = 0;
        for (int i = 0; i < size; i++) {
            total_size += strlen(arr[i]);
        }
        percentage = (double)total_size / MAX_SIZE * 100.0;

        printf("\nRAM usage: %.2f%%\n", percentage);
        printf("Total size: %d bytes\n", total_size);
        printf("Number of strings: %d\n", size);

        printf("\nPress 'a' to add a string...\n");
        printf("Press 'r' to remove a string...\n");
        printf("Press 'q' to quit...\n");

        char choice;
        scanf(" %c", &choice);

        switch (choice) {
        case 'a':
            char *new_str = (char *)malloc(100);
            scanf(" %s", new_str);
            arr[size++] = new_str;
            printf("String added!\n");
            break;
        case 'r':
            if (size > 0) {
                free(arr[--size]);
                arr[size] = NULL;
                printf("String removed!\n");
            }
            break;
        case 'q':
            printf("Exiting...\n");
            exit(0);
        default:
            printf("Invalid choice!\n");
        }

        getchar();
    }

    return 0;
}