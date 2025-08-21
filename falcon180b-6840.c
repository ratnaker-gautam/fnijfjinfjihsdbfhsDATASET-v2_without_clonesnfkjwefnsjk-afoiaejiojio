//Falcon-180B DATASET v1.0 Category: Mortgage Calculator ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159
#define EARTH_RADIUS 6371

// Function to calculate distance between two coordinates
double calculateDistance(double lat1, double lon1, double lat2, double lon2) {
    double dLat = lat2 - lat1;
    double dLon = lon2 - lon1;
    double a = sin(dLat/2) * sin(dLat/2) + cos(lat1*PI/180) * cos(lat2*PI/180) * sin(dLon/2) * sin(dLon/2);
    double c = 2 * atan2(sqrt(a), sqrt(1-a));
    return EARTH_RADIUS * c;
}

int main() {
    double mortgageAmount, downPayment, interestRate, monthlyPayment, totalInterest, totalPayment, distance;
    int numYears;

    // Get user input for mortgage amount
    printf("Enter mortgage amount: ");
    scanf("%lf", &mortgageAmount);

    // Get user input for down payment
    printf("Enter down payment: ");
    scanf("%lf", &downPayment);

    // Get user input for interest rate
    printf("Enter interest rate: ");
    scanf("%lf", &interestRate);

    // Get user input for number of years
    printf("Enter number of years: ");
    scanf("%d", &numYears);

    // Calculate monthly payment
    monthlyPayment = (mortgageAmount - downPayment) * (interestRate / 1200) / (1 - pow(1 + (interestRate / 1200), -numYears * 12));

    // Calculate total interest paid
    totalInterest = (monthlyPayment * numYears * 12) - mortgageAmount;

    // Calculate total payment
    totalPayment = mortgageAmount + totalInterest;

    // Ask user for starting and ending coordinates
    printf("Enter starting coordinates (latitude and longitude): ");
    scanf("%lf %lf", &distance, &distance);
    printf("Enter ending coordinates (latitude and longitude): ");
    scanf("%lf %lf", &distance, &distance);

    // Calculate distance between starting and ending coordinates
    distance = calculateDistance(distance, distance, distance, distance);

    // Calculate monthly payment based on distance traveled
    monthlyPayment = (mortgageAmount - downPayment) * (interestRate / 1200) / (1 - pow(1 + (interestRate / 1200), -distance / (EARTH_RADIUS * 100)));

    // Calculate total interest paid based on distance traveled
    totalInterest = (monthlyPayment * distance / (EARTH_RADIUS * 100)) - mortgageAmount;

    // Calculate total payment based on distance traveled
    totalPayment = mortgageAmount + totalInterest;

    // Print results
    printf("Monthly payment: $%.2f\n", monthlyPayment);
    printf("Total interest paid: $%.2f\n", totalInterest);
    printf("Total payment: $%.2f\n", totalPayment);

    return 0;
}