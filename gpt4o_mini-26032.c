//GPT-4o-mini DATASET v1.0 Category: Bitwise operations ; Style: expert-level
#include <stdio.h>
#include <stdint.h>
#include <unistd.h>

#define MAX_HOUR 23
#define MAX_MINUTE 59
#define MAX_SECOND 59

typedef struct {
    uint8_t hours;
    uint8_t minutes;
    uint8_t seconds;
} Time;

// Function to set time using bitwise operations
void setTime(Time* t, uint32_t timeValue) {
    t->hours = (timeValue >> 12) & 0x0F;    // Get upper 4 bits for hours
    t->minutes = (timeValue >> 6) & 0x3F;   // Get next 6 bits for minutes
    t->seconds = timeValue & 0x3F;          // Get lower 6 bits for seconds
}

// Function to get time as a single integer using bitwise operations
uint32_t getTimeValue(Time* t) {
    return (t->hours << 12) | (t->minutes << 6) | t->seconds;
}

// Function to increment time
void incrementTime(Time* t) {
    t->seconds++;
    if (t->seconds > MAX_SECOND) {
        t->seconds = 0;
        t->minutes++;
    }
    if (t->minutes > MAX_MINUTE) {
        t->minutes = 0;
        t->hours++;
    }
    if (t->hours > MAX_HOUR) {
        t->hours = 0;
    }
}

// Function to display the time in binary format
void displayTime(const Time* t) {
    printf("Current Time: %02u:%02u:%02u\n", t->hours, t->minutes, t->seconds);
    printf("   Hour in binary: %04b\n", t->hours);
    printf(" Minute in binary: %06b\n", t->minutes);
    printf("  Second in binary: %06b\n", t->seconds);
}

// Function to run the binary clock simulation
void runBinaryClock() {
    Time currentTime = {0, 0, 0}; // Start at 00:00:00
    while (1) {
        displayTime(&currentTime);
        incrementTime(&currentTime);
        sleep(1); // Sleep for 1 second
        printf("\033[H\033[J"); // Clear the console for next display
    }
}

int main() {
    printf("Welcome to the Binary Clock Simulation!\n");
    runBinaryClock();
    return 0;
}