//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Define the speed of light
#define SPEED_OF_LIGHT 299792458.0

// Define the time travel function
double time_travel(double time_difference) {
    // Calculate the distance traveled by light during the time difference
    double distance = SPEED_OF_LIGHT * time_difference;
    // Calculate the time dilation factor
    double gamma = 1.0 / sqrt(1.0 - pow(distance, 2.0) / pow(SPEED_OF_LIGHT, 2.0));
    // Calculate the time difference experienced by the time traveler
    return time_difference / gamma;
}

int main() {
    // Get the current time
    time_t current_time = time(NULL);
    // Convert the current time to a readable format
    struct tm* time_info = localtime(&current_time);
    char time_string[80];
    strftime(time_string, 80, "%Y-%m-%d %H:%M:%S", time_info);
    // Print the current time
    printf("Current time: %s\n", time_string);
    // Get the time travel destination
    char destination_time_string[80];
    printf("Enter the destination time (YYYY-MM-DD HH:MM:SS): ");
    scanf("%s", destination_time_string);
    // Convert the destination time string to a time_t value
    struct tm destination_time_info;
    strptime(destination_time_string, "%Y-%m-%d %H:%M:%S", &destination_time_info);
    time_t destination_time = mktime(&destination_time_info);
    // Calculate the time difference between the current time and the destination time
    double time_difference = difftime(destination_time, current_time);
    // Calculate the time dilation factor
    double gamma = 1.0 / sqrt(1.0 - pow(time_difference * SPEED_OF_LIGHT, 2.0));
    // Calculate the time experienced by the time traveler
    double experienced_time = time_difference / gamma;
    // Calculate the time difference between the destination time and the experienced time
    double return_time_difference = destination_time - current_time - time_difference;
    // Print the results
    printf("Time travel duration: %.2f seconds\n", time_difference);
    printf("Time dilation factor: %.2f\n", gamma);
    printf("Experienced time: %.2f seconds\n", experienced_time);
    printf("Return time difference: %.2f seconds\n", return_time_difference);
    return 0;
}