//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct MemoryMemory {
    char *name;
    char *message;
};

void cherishMoments(struct MemoryMemory *memory) {
    printf("Cherished Moments of Love:\n");
    printf("-------------------------------------------------\n");
    printf("Dear %s, I want to express my feelings:\n", memory->name);
    printf("%s\n", memory->message);
}

void freeLoveMemo(struct MemoryMemory *memory) {
    free(memory->name);
    free(memory->message);
    free(memory);
}

struct MemoryMemory *createLoveMemo(const char *loverName, const char *loveMessage) {
    struct MemoryMemory *newMemory = (struct MemoryMemory *)malloc(sizeof(struct MemoryMemory));
    if (newMemory == NULL) {
        fprintf(stderr, "Memory allocation failed for newMemory!\n");
        exit(1);
    }
    
    newMemory->name = (char *)malloc(strlen(loverName) + 1);
    if (newMemory->name == NULL) {
        fprintf(stderr, "Memory allocation failed for lover's name!\n");
        free(newMemory);
        exit(1);
    }
    strcpy(newMemory->name, loverName);
    
    newMemory->message = (char *)malloc(strlen(loveMessage) + 1);
    if (newMemory->message == NULL) {
        fprintf(stderr, "Memory allocation failed for love message!\n");
        free(newMemory->name);
        free(newMemory);
        exit(1);
    }
    strcpy(newMemory->message, loveMessage);
    
    return newMemory;
}

int main() {
    printf("Welcome to the Eternal Love Letters!\n");
    
    const char *loverName = "Juliet";
    const char *loveMessage =
        "In the garden of my heart, you are the rose that never fades. "
        "With every whispered secret, our souls intertwine like vines, "
        "growing stronger with the passage of time.";

    struct MemoryMemory *loveMemo = createLoveMemo(loverName, loveMessage);
    
    cherishMoments(loveMemo);
    
    freeLoveMemo(loveMemo);
    
    printf("Thank you for cherishing the moments with us!\n");
    return 0;
}