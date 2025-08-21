//Gemma-7B DATASET v1.0 Category: Intrusion detection system ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024

typedef struct IntrusionDetectionSystem {
    char buffer[MAX_BUFFER_SIZE];
    int index;
    int threshold;
    int flag;
} IntrusionDetectionSystem;

IntrusionDetectionSystem intrusionDetectionSystem;

void initializeIntrusionDetectionSystem() {
    intrusionDetectionSystem.index = 0;
    intrusionDetectionSystem.threshold = 3;
    intrusionDetectionSystem.flag = 0;
}

void addToIntrusionDetectionSystem(char data) {
    intrusionDetectionSystem.buffer[intrusionDetectionSystem.index] = data;
    intrusionDetectionSystem.index++;

    if (intrusionDetectionSystem.index >= MAX_BUFFER_SIZE - 1) {
        intrusionDetectionSystem.index = 0;
    }

    if (intrusionDetectionSystem.flag == 0) {
        if (intrusionDetectionSystem.index >= intrusionDetectionSystem.threshold) {
            intrusionDetectionSystem.flag = 1;
            printf("Possible intrusion detected!\n");
        }
    }
}

int main() {
    initializeIntrusionDetectionSystem();

    // Simulate data flow
    addToIntrusionDetectionSystem('a');
    addToIntrusionDetectionSystem('b');
    addToIntrusionDetectionSystem('c');
    addToIntrusionDetectionSystem('a');
    addToIntrusionDetectionSystem('b');
    addToIntrusionDetectionSystem('c');

    return 0;
}