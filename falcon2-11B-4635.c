//Falcon2-11B DATASET v1.0 Category: Educational ; Style: introspective
#include <stdio.h>

int main() {
    // This program prints "Hello World!"
    printf("Hello, World!\n");

    // This program asks the user for their name and then prints a personalized greeting
    char name[100];
    printf("What is your name? ");
    fgets(name, sizeof(name), stdin);
    printf("Hello, %s!\n", name);

    // This program demonstrates the use of a loop to print the integers from 1 to 10
    for (int i = 1; i <= 10; i++) {
        printf("%d ", i);
    }

    // This program demonstrates the use of a switch statement to determine the day of the week
    int day = 2;
    switch (day) {
        case 1:
            printf("Monday");
            break;
        case 2:
            printf("Tuesday");
            break;
        case 3:
            printf("Wednesday");
            break;
        case 4:
            printf("Thursday");
            break;
        case 5:
            printf("Friday");
            break;
        case 6:
            printf("Saturday");
            break;
        case 7:
            printf("Sunday");
            break;
        default:
            printf("Invalid day");
            break;
    }

    // This program demonstrates the use of a function to calculate the area of a circle
    float radius = 5.0;
    float area = 3.14159 * radius * radius;
    printf("The area of the circle with radius %f is %.2f\n", radius, area);

    // This program demonstrates the use of a struct to represent a person's information
    struct Person {
        char name[100];
        int age;
        char gender;
    };

    struct Person person = {
       .name = "John Doe",
       .age = 25,
       .gender = 'M'
    };

    printf("Name: %s\nAge: %d\nGender: %c\n", person.name, person.age, person.gender);

    // This program demonstrates the use of pointers and arrays
    int arr[] = {1, 2, 3, 4, 5};
    int* ptr = arr;

    printf("Array elements: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");

    printf("Pointer to array: ");
    for (int i = 0; i < 5; i++) {
        printf("%d ", *ptr);
        ptr++;
    }
    printf("\n");

    // This program demonstrates the use of dynamic memory allocation and deallocation
    int* nums = NULL;
    int size = 10;
    nums = malloc(size * sizeof(int));

    if (nums == NULL) {
        printf("Failed to allocate memory\n");
    } else {
        printf("Allocated memory successfully\n");

        // Populate the array with random numbers
        for (int i = 0; i < size; i++) {
            nums[i] = rand() % 100;
        }

        // Print the array elements
        printf("Array elements: ");
        for (int i = 0; i < size; i++) {
            printf("%d ", nums[i]);
        }
        printf("\n");

        // Free the memory
        free(nums);
    }

    return 0;
}