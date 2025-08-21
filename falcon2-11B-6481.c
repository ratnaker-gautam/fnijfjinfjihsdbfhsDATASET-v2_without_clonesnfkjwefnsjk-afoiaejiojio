//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: multivariable
#include <stdio.h>
#include <stdbool.h>

typedef struct {
    int size;
    int start;
    int end;
} Tower;

bool move_disk(Tower* source, Tower* destination, Tower* buffer) {
    if (source->size == 1) {
        destination->start = source->end;
        destination->end = source->start;
        return true;
    }
    
    bool result = false;
    int disk = source->start;
    int buffer_disk = buffer->start;
    for (int i = 1; i <= source->size; i++) {
        if (disk!= source->end && disk!= buffer->start && buffer_disk!= destination->start) {
            if (move_disk(source, buffer, destination)) {
                result = true;
            }
            buffer_disk = disk;
            disk = source->end;
            source->end = buffer->start;
            buffer->start = disk;
        }
    }
    if (result) {
        destination->start = buffer->start;
        destination->end = buffer->end;
        return true;
    }
    return false;
}

int main() {
    Tower source, buffer, destination;
    source.size = 3;
    source.start = 1;
    source.end = 3;
    buffer.size = 1;
    buffer.start = 2;
    buffer.end = 2;
    destination.size = 1;
    destination.start = 4;
    destination.end = 4;
    
    if (move_disk(&source, &destination, &buffer)) {
        printf("Moved disk from source to destination.\n");
    } else {
        printf("Failed to move disk from source to destination.\n");
    }
    
    return 0;
}