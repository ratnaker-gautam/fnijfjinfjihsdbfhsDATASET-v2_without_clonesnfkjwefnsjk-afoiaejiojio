//GEMINI-pro DATASET v1.0 Category: RAM usage monitor ; Style: visionary
#include <assert.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <stdio.h>

#define SCREEN_WIDTH  80
#define SCREEN_HEIGHT 25

typedef struct {
    uint8_t* start;
    uint8_t* end;
} memory_region;

typedef struct {
    memory_region* regions;
    size_t num_regions;
    size_t total_size;
    size_t used_size;
} memory_map;

void init_memory_map(memory_map* map, memory_region* regions, size_t num_regions) {
    map->regions = regions;
    map->num_regions = num_regions;
    map->total_size = 0;
    map->used_size = 0;
    for (size_t i = 0; i < num_regions; ++i) {
        map->total_size += regions[i].end - regions[i].start;
    }
}

bool allocate_memory(memory_map* map, size_t size, uint8_t** ptr) {
    if (size <= 0) {
        return false;
    }
    for (size_t i = 0; i < map->num_regions; ++i) {
        memory_region* region = &map->regions[i];
        size_t region_size = region->end - region->start;
        if (region_size < size || map->used_size + size > map->total_size) {
            continue;
        }
        for (size_t j = 0; j < region_size - size; ++j) {
            bool free = true;
            for (size_t k = j; k < j + size; ++k) {
                if (region->start[k] != 0) {
                    free = false;
                    break;
                }
            }
            if (free) {
                *ptr = region->start + j;
                map->used_size += size;
                return true;
            }
        }
    }
    return false;
}

void free_memory(memory_map* map, uint8_t* ptr, size_t size) {
    if (ptr == NULL || size <= 0) {
        return;
    }
    for (size_t i = 0; i < map->num_regions; ++i) {
        memory_region* region = &map->regions[i];
        size_t region_size = region->end - region->start;
        if (ptr < region->start || ptr >= region->end) {
            continue;
        }
        for (size_t j = 0; j < region_size - size; ++j) {
            if (region->start + j == ptr) {
                memset(ptr, 0, size);
                map->used_size -= size;
                return;
            }
        }
    }
}

void print_memory_map(memory_map* map) {
    printf("Memory map:\n");
    printf("Total size: %zu bytes\n", map->total_size);
    printf("Used size: %zu bytes\n", map->used_size);
    printf("Regions:\n");
    for (size_t i = 0; i < map->num_regions; ++i) {
        memory_region* region = &map->regions[i];
        printf("  - Start: %p\n", region->start);
        printf("    - End: %p\n", region->end);
        printf("    - Size: %zu bytes\n", region->end - region->start);
    }
}

int main() {
    memory_region regions[] = {
        { .start = (uint8_t*)0x00000000, .end = (uint8_t*)0x00001000 },
        { .start = (uint8_t*)0x00002000, .end = (uint8_t*)0x00003000 },
        { .start = (uint8_t*)0x00004000, .end = (uint8_t*)0x00005000 }
    };
    memory_map map;
    init_memory_map(&map, regions, sizeof(regions) / sizeof(memory_region));

    uint8_t* ptr1;
    if (allocate_memory(&map, 1024, &ptr1)) {
        printf("Allocated 1024 bytes at %p\n", ptr1);
    } else {
        printf("Failed to allocate 1024 bytes\n");
    }

    uint8_t* ptr2;
    if (allocate_memory(&map, 2048, &ptr2)) {
        printf("Allocated 2048 bytes at %p\n", ptr2);
    } else {
        printf("Failed to allocate 2048 bytes\n");
    }

    free_memory(&map, ptr1, 1024);
    printf("Freed 1024 bytes at %p\n", ptr1);

    print_memory_map(&map);

    return 0;
}