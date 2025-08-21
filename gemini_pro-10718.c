//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: enthusiastic
// Let's embark on an exciting memory management expedition with this C program!

#include <stdio.h>
#include <stdlib.h>

// Meet our memory management ensemble: malloc, free, and realloc
void* allocateMemory(size_t size) {
    printf("Ding-dong! Allocating %lu bytes of memory...\n", size);
    return malloc(size);
}

void deallocateMemory(void* pointer) {
    printf("Farewell, memory! Deallocating %p...\n", pointer);
    free(pointer);
}

void* resizeMemory(void* pointer, size_t newSize) {
    printf("Shape-shifting time! Resizing %p to %lu bytes...\n", pointer, newSize);
    return realloc(pointer, newSize);
}

int main() {
    // Act 1: Memory Allocation
    // Behold, our dynamic memory allocation magic!
    int* numbers = (int*)allocateMemory(sizeof(int) * 10);
    if (numbers == NULL) {
        printf("Oops, memory allocation failed! Exiting gracefully...\n");
        return 1;
    }
    printf("Ta-da! Memory allocated at %p for %lu numbers.\n", numbers, 10);

    // Act 2: Memory Usage
    // Let's fill our allocated memory with intriguing numbers!
    for (int i = 0; i < 10; i++) {
        numbers[i] = i * i;
        printf("Memory location %p holds the captivating number %d.\n", &numbers[i], numbers[i]);
    }

    // Act 3: Memory Resizing
    // Time for a makeover! Let's expand our memory to accommodate more numbers.
    int* expandedNumbers = (int*)realloc(numbers, sizeof(int) * 20);
    if (expandedNumbers == NULL) {
        printf("Oops, memory resizing failed! Exiting with style...\n");
        return 1;
    }
    printf("Memory resized successfully to %p for %lu numbers.\n", expandedNumbers, 20);
    
    // Act 4: Memory Cleanup
    // Let's bid farewell to our allocated memory.
    deallocateMemory(expandedNumbers);
    printf("Memory at %p has been released back to the wild!\n", expandedNumbers);
    
    // Epilogue: Farewell, my friends!
    // We've completed our memory management adventure.
    printf("Well done, fellow memory explorers! We've mastered the art of memory allocation, usage, and deallocation.\n");
    return 0;
}