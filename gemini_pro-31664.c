//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

// Our Memory Magician
typedef struct MemoryMaster {
    void *memory;
    size_t size;
} MemoryMaster;

// Summon a Block of Memory
MemoryMaster summonBlock(size_t size) {
    MemoryMaster block;
    block.memory = malloc(size);
    block.size = size;
    if (!block.memory) {
        perror("Memory summoning failed!");
        exit(1);
    }
    printf("Memory block summoned! Size: %lu bytes\n", size);
    return block;
}

// Vanish the Memory Block
void vanishBlock(MemoryMaster *block) {
    if (block->memory) {
        free(block->memory);
        printf("Memory block vanished! Size: %lu bytes\n", block->size);
        block->memory = NULL;
        block->size = 0;
    }
}

int main() {
    // Let's summon some radiant blocks!
    MemoryMaster block1 = summonBlock(1024);
    MemoryMaster block2 = summonBlock(2048);

    // Time to make some changes!
    printf("Changing the first block's size to 512 bytes\n");
    realloc(block1.memory, 512);
    block1.size = 512;

    // Let's inspect the blocks!
    printf("Block 1: Address: %p, Size: %lu bytes\n", block1.memory, block1.size);
    printf("Block 2: Address: %p, Size: %lu bytes\n", block2.memory, block2.size);

    // Time to bid farewell!
    vanishBlock(&block1);
    vanishBlock(&block2);

    printf("Memory blocks have returned to the void! Goodbye!\n");
    return 0;
}