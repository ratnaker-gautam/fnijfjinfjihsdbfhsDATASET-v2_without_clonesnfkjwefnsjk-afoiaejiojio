//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: excited
#include <stdio.h>

// Function prototypes: who's ready for a party?
int factorial(int n); // This one's a classic, like a timeless disco tune!
void printReversedString(char *str); // A linguistic gymnast, flipping words like a pro!
int fibonacci(int n); // The golden ratio in action, spiraling towards infinity!
void hanoi(int n, char from, char to, char aux); // Towers of fun, shuffling disks like a master strategist!

int main() {
    // Let's get this party started!
    printf("Welcome to the Recursion Carnival!\n");

    // Factorial: a dance of numbers, multiplying their way to greatness!
    int num = 5;
    printf("Factorial of %d: %d\n", num, factorial(num)); // Watch it soar!

    // Word reversal: a linguistic acrobatics show!
    char str[] = "Hello, world!";
    printf("Reversed string: ");
    printReversedString(str); // Flipping those letters like a pro!

    // Fibonacci: nature's mathematical masterpiece!
    int nthFibonacci = 10;
    printf("Fibonacci number %d: %d\n", nthFibonacci, fibonacci(nthFibonacci)); // Witness the spiral dance!

    // Towers of Hanoi: a strategic puzzle that'll make your brain sweat!
    int numDisks = 3;
    hanoi(numDisks, 'A', 'C', 'B'); // Watch those disks shift like magic!

    // And now, for the grand finale: a recursive tree!
    int treeDepth = 5;
    printf("Recursive Tree:\n");
    printTree(treeDepth);

    return 0; // Party over!
}

// Recursive factorial: a whimsical dance of numbers!
int factorial(int n) {
    if (n <= 1) { // Base case: the dance ends here!
        return 1;
    } else { // Recursive step: the numbers keep multiplying!
        return n * factorial(n - 1);
    }
}

// String reversal: a linguistic twister that turns words inside out!
void printReversedString(char *str) {
    if (*str == '\0') { // Base case: reached the end of the string!
        return;
    } else {
        printReversedString(str + 1); // Recursive step: explore the string backwards!
        putchar(*str); // Print the current character, revealing the reversed word!
    }
}

// Fibonacci: a mesmerizing sequence where each number embraces its past!
int fibonacci(int n) {
    if (n <= 1) { // Base case: the sequence begins here!
        return 1;
    } else {
        return fibonacci(n - 1) + fibonacci(n - 2); // Recursive step: the sequence unfurls, adding its past!
    }
}

// Towers of Hanoi: a strategic masterpiece that'll put your mind to the test!
void hanoi(int n, char from, char to, char aux) {
    if (n == 1) { // Base case: just one disk, move it!
        printf("Move disk %d from %c to %c\n", n, from, to);
    } else {
        hanoi(n - 1, from, aux, to); // Recursive step: move n-1 disks to the auxiliary rod!
        printf("Move disk %d from %c to %c\n", n, from, to); // Then move the nth disk to the target rod!
        hanoi(n - 1, aux, to, from); // Recursive step: move the n-1 disks back to the target rod, using the auxiliary rod!
    }
}

// Recursive Tree: a visual symphony of branches, unfolding before your eyes!
void printTree(int depth) {
    if (depth <= 0) { // Base case: the tree has reached its peak!
        return;
    } else {
        printTree(depth - 1); // Recursive step: dive deeper into the branches!
        for (int i = 0; i < depth; i++) {
            putchar('*'); // Draw a line of stars, symbolizing the flourishing leaves!
        }
        putchar('\n'); // Move to a new line, preparing for the next level of branches!
    }
}