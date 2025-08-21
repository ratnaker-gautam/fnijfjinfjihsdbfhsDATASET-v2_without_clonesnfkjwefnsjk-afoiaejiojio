//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>

// Custom data structure to track memory usage
typedef struct {
    size_t allocated;  // Total memory allocated
    size_t freed;     // Total memory freed
} MemoryTracker;

// Initialize the memory tracker
MemoryTracker tracker = {0, 0};

// Allocate memory and update the tracker
void* my_malloc(size_t size) {
    void* ptr = malloc(size);
    if (ptr != NULL) {
        tracker.allocated += size;
    }
    return ptr;
}

// Free memory and update the tracker
void my_free(void* ptr) {
    if (ptr != NULL) {
        tracker.freed += malloc_usable_size(ptr);
        free(ptr);
    }
}

// Monitor RAM usage in a loop and report periodically
int main() {
    struct rusage usage;
    int interval = 1;  // Report interval in seconds
    int count = 0;
    
    printf("Initializing RAM usage monitor...\n");
    
    // Start the monitoring loop
    while (1) {
        count++;
        
        // Get current RAM usage statistics
        getrusage(RUSAGE_SELF, &usage);
        
        // Calculate and display the current RAM usage
        printf("Memory usage after %d seconds:\n", count * interval);
        printf("  Total allocated:   %lu kB\n", tracker.allocated / 1024);
        printf("  Total freed:      %lu kB\n", tracker.freed / 1024);
        printf("  Resident set size: %lu kB\n\n", usage.ru_maxrss);
        
        sleep(interval);
    }
    
    return 0;
}