//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// A serene memory management program

// Allocate memory in a tranquil manner
void* AllocateMemory(size_t size) {
    printf("Gently requesting %lu bytes of memory...\n", size);
    void* ptr = malloc(size);
    if (ptr == NULL) {
        printf("Oops, there was a ripple in the fabric of memory!");
        exit(1);
    }
    printf("Memory allocated with grace.\n");
    return ptr;
}

// Deallocate memory gracefully
void DeallocateMemory(void* ptr) {
    printf("Releasing the memory back to the cosmic ether...\n");
    free(ptr);
    printf("Memory released with tranquility.\n");
}

// Main function where the serenity unfolds
int main() {
    printf("Welcome to the tranquil realm of memory management.\n");

    // Allocate memory for a gentle breeze
    float* windSpeed = AllocateMemory(sizeof(float));
    *windSpeed = 10.5f;
    printf("The wind is blowing softly at %.1f meters per second.\n", *windSpeed);

    // Resize the breeze with utmost serenity
    printf("The breeze is picking up strength...");
    windSpeed = realloc(windSpeed, 2 * sizeof(float));
    windSpeed[1] = 15.0f;
    printf("Now the wind is a gentle breeze with speeds of %.1f and %.1f meters per second.\n", windSpeed[0], windSpeed[1]);

    // Deallocate the breeze with gratitude
    printf("The breeze is calming down...");
    DeallocateMemory(windSpeed);

    // Allocate memory for a tranquil lake
    int* lakeDepth = AllocateMemory(sizeof(int));
    *lakeDepth = 12;
    printf("The lake is serenely deep at %d meters.\n", *lakeDepth);

    // Deallocate the lake with utmost respect
    printf("The lake is evaporating into the sky...");
    DeallocateMemory(lakeDepth);

    printf("May your memory management journey be filled with peace and harmony.\n");
    return 0;
}