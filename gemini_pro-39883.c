//GEMINI-pro DATASET v1.0 Category: GPS Navigation Simulation ; Style: intelligent
#include <stdio.h>
#include <math.h>

// User-defined data type for representing a point on the Earth
typedef struct {
    double latitude;
    double longitude;
} Point;

// Function to calculate the distance between two points on the Earth
double distance(Point p1, Point p2) {
    // Convert latitude and longitude to radians
    double lat1 = p1.latitude * M_PI / 180;
    double lon1 = p1.longitude * M_PI / 180;
    double lat2 = p2.latitude * M_PI / 180;
    double lon2 = p2.longitude * M_PI / 180;

    // Calculate the difference in latitude and longitude
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;

    // Calculate the square of the distance
    double a = pow(sin(dLat / 2), 2) + cos(lat1) * cos(lat2) * pow(sin(dLon / 2), 2);

    // Calculate the distance
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    // Convert radians to kilometers
    double distance = c * 6371; // Earth's radius in kilometers

    return distance;
}

// Main function
int main() {
    // Define the starting and ending points
    Point start = {40.7127, -74.0059}; // New York City
    Point end = {37.7749, -122.4194}; // San Francisco

    // Calculate the distance between the two points
    double distance_km = distance(start, end);

    // Convert kilometers to miles
    double distance_miles = distance_km * 0.621371;

    // Print the distance
    printf("The distance between New York City and San Francisco is approximately %.2f miles.\n", distance_miles);

    return 0;
}