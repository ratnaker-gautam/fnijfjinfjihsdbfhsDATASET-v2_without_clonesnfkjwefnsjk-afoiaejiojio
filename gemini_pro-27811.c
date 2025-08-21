//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to calculate the signal strength
int calculateSignalStrength(int rssi) {
    int signalStrength;
    if (rssi <= -100) {
        signalStrength = 0;
    } else if (rssi <= -90) {
        signalStrength = 1;
    } else if (rssi <= -80) {
        signalStrength = 2;
    } else if (rssi <= -70) {
        signalStrength = 3;
    } else if (rssi <= -60) {
        signalStrength = 4;
    } else {
        signalStrength = 5;
    }
    return signalStrength;
}

// Function to print the signal strength in a Sherlock Holmes style
void printSignalStrength(int signalStrength) {
    switch (signalStrength) {
        case 0:
            printf("Elementary, my dear Watson! The signal is barely a whisper.");
            break;
        case 1:
            printf("Quite faint, my dear fellow. The signal is like a distant echo.");
            break;
        case 2:
            printf("Not bad, my good man. The signal is growing stronger.");
            break;
        case 3:
            printf("Excellent, my faithful companion. The signal is quite strong.");
            break;
        case 4:
            printf("Remarkable, my esteemed colleague. The signal is almost at its peak.");
            break;
        case 5:
            printf("Magnificent, my ingenious friend. The signal is as strong as the sun.");
            break;
    }
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random RSSI value
    int rssi = rand() % -100;

    // Calculate the signal strength
    int signalStrength = calculateSignalStrength(rssi);

    // Print the signal strength in a Sherlock Holmes style
    printSignalStrength(signalStrength);

    return 0;
}