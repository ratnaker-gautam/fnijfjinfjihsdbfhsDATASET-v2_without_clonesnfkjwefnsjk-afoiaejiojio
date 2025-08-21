//Falcon-180B DATASET v1.0 Category: Educational ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void intro() {
    printf("Welcome to the Cyberpunk Educational Program!\n");
    printf("In this program, you will learn how to code in C like a true hacker.\n");
    printf("Are you ready to begin?\n");
}

void lesson1() {
    printf("Lesson 1: Variables and Data Types\n");
    printf("In this lesson, you will learn how to declare and use variables in C.\n");
    printf("Let's start by declaring an integer variable called 'age'.\n");
    int age = 25;
    printf("Your age is %d.\n", age);
}

void lesson2() {
    printf("Lesson 2: Control Structures\n");
    printf("In this lesson, you will learn how to use if-else statements and loops in C.\n");
    int choice = rand() % 2;
    if (choice == 0) {
        printf("You chose heads.\n");
    } else {
        printf("You chose tails.\n");
    }
}

void lesson3() {
    printf("Lesson 3: Functions\n");
    printf("In this lesson, you will learn how to create and use functions in C.\n");
    void greet(char* name) {
        printf("Hello, %s! How are you today?\n", name);
    }
    greet("Hacker");
}

void lesson4() {
    printf("Lesson 4: Arrays\n");
    printf("In this lesson, you will learn how to use arrays in C.\n");
    int numbers[5] = {1, 2, 3, 4, 5};
    for (int i = 0; i < 5; i++) {
        printf("%d ", numbers[i]);
    }
}

void lesson5() {
    printf("Lesson 5: Pointers\n");
    printf("In this lesson, you will learn how to use pointers in C.\n");
    int num = 42;
    int* pointer = &num;
    printf("The value of num is %d.\n", *pointer);
}

int main() {
    srand(time(NULL));
    intro();
    lesson1();
    lesson2();
    lesson3();
    lesson4();
    lesson5();
    return 0;
}