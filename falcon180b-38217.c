//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000

int main() {
    srand(time(NULL));
    int arr[SIZE];
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 256;
    }
    int choice;
    do {
        printf("Enter your choice:\n");
        printf("1. Bitwise AND operation\n");
        printf("2. Bitwise OR operation\n");
        printf("3. Bitwise XOR operation\n");
        printf("4. Bitwise NOT operation\n");
        printf("5. Bitwise shift left operation\n");
        printf("6. Bitwise shift right operation\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                for (int i = 0; i < SIZE; i++) {
                    printf("%d AND %d = %d\n", arr[i], 0xFF, arr[i] & 0xFF);
                }
                break;
            case 2:
                for (int i = 0; i < SIZE; i++) {
                    printf("%d OR %d = %d\n", arr[i], 0xFF, arr[i] | 0xFF);
                }
                break;
            case 3:
                for (int i = 0; i < SIZE; i++) {
                    printf("%d XOR %d = %d\n", arr[i], 0xFF, arr[i] ^ 0xFF);
                }
                break;
            case 4:
                for (int i = 0; i < SIZE; i++) {
                    printf("%d NOT = %d\n", arr[i], ~arr[i]);
                }
                break;
            case 5:
                for (int i = 0; i < SIZE; i++) {
                    printf("%d shift left by 4 = %d\n", arr[i], arr[i] << 4);
                }
                break;
            case 6:
                for (int i = 0; i < SIZE; i++) {
                    printf("%d shift right by 4 = %d\n", arr[i], arr[i] >> 4);
                }
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice!= 0);
    return 0;
}