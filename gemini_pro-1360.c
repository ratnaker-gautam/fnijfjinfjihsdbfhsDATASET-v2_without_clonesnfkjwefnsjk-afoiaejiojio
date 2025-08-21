//GEMINI-pro DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Sample WiFi signal strength data
int data[] = {
    -80, -75, -70, -65, -60, -55, -50, -45, -40, -35, -30
};

// Number of data points
#define DATA_SIZE sizeof(data) / sizeof(int)

int main() {
    // Introduction
    printf("Welcome to the Wi-Fi Signal Strength Analyzer! Let's embark on a thrilling adventure to decode the mysteries of your Wi-Fi network.\n\n");

    // Displaying data
    printf("Here's a glimpse into your Wi-Fi signal strength data:\n");
    for (int i = 0; i < DATA_SIZE; i++) {
        printf("%d dBm ", data[i]);
    }
    printf("\n\n");

    // Calculate average signal strength
    int sum = 0;
    for (int i = 0; i < DATA_SIZE; i++) {
        sum += data[i];
    }
    double average = (double) sum / DATA_SIZE;
    printf("The average signal strength is: %.2f dBm\n\n", average);

    // Calculate standard deviation
    double sd = 0;
    for (int i = 0; i < DATA_SIZE; i++) {
        sd += pow(data[i] - average, 2);
    }
    sd = sqrt(sd / (DATA_SIZE - 1));
    printf("The standard deviation of the signal strength is: %.2f dBm\n\n", sd);

    // Interpreting the results
    if (average < -85) {
        printf("Oops, your signal is too weak! It's like a faint whisper trying to reach your ears.\n");
    } else if (average < -75) {
        printf("Your signal is a bit underwhelming, like a shy voice struggling to be heard.\n");
    } else if (average < -65) {
        printf("Your signal is moderate, like a casual conversation at a cozy café.\n");
    } else if (average < -55) {
        printf("Your signal is strong, like a lively chat among friends.\n");
    } else {
        printf("Wow, your signal is excellent! It's like a booming voice that fills the room with confidence.\n");
    }

    // Conclusion
    printf("\nWell, there you have it! Your Wi-Fi signal has been analyzed, and we hope you've gained valuable insights into its strength and consistency. May your Wi-Fi adventures be filled with fast speeds and stable connections.\n\n");
    return 0;
}