//Falcon-180B DATASET v1.0 Category: GPS Navigation Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846
#define RADIUS 6371.01 // Earth's radius in km

// Function to calculate distance between two points on a sphere
double distance(double lat1, double lon1, double lat2, double lon2)
{
    double dLat = (lat2 - lat1) * PI / 180;
    double dLon = (lon2 - lon1) * PI / 180;
    double a = sin(dLat / 2) * sin(dLat / 2) + cos(lat1 * PI / 180) * cos(lat2 * PI / 180) * sin(dLon / 2) * sin(dLon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));
    return RADIUS * c; // Distance in km
}

int main()
{
    double lat1, lon1, lat2, lon2;
    char choice;

    // Get starting location from user
    printf("Enter your current location (latitude and longitude):\n");
    scanf("%lf %lf", &lat1, &lon1);

    // Main navigation loop
    while (1)
    {
        // Display menu options
        printf("\nNavigation Menu:\n");
        printf("1. Enter destination coordinates\n");
        printf("2. Calculate distance to destination\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf(" %c", &choice);

        // Process user choice
        switch (choice)
        {
        case '1':
            // Get destination location from user
            printf("Enter destination coordinates (latitude and longitude):\n");
            scanf("%lf %lf", &lat2, &lon2);
            break;

        case '2':
            // Calculate distance between current and destination locations
            double distance_km = distance(lat1, lon1, lat2, lon2);
            printf("Distance to destination: %.2lf km\n", distance_km);
            break;

        case '3':
            // Exit program
            printf("Exiting program...\n");
            exit(0);

        default:
            printf("Invalid choice. Please try again.\n");
            break;
        }
    }

    return 0;
}