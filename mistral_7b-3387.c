//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Structure to hold input data
typedef struct {
    double ufo_sightings;
    double abductions;
    double crop_circles;
    double animal_mutilations;
    double unexplained_phenomena;
} InputData;

// Function to calculate alien invasion probability
double calculate_probability(InputData data) {
    const double base_rate = 0.0001; // Base probability of alien invasion

    double total_anomalies = data.ufo_sightings + data.abductions + data.crop_circles + data.animal_mutilations + data.unexplained_phenomena;

    double anomaly_scores[5] = {0.2, 0.5, 0.3, 0.1, 0.1}; // Weights for each anomaly type

    double probability = base_rate;

    for (int i = 0; i < 5; i++) {
        probability += anomaly_scores[i] * pow(total_anomalies / 100000.0, i + 1); // Logistic regression-style calculation
    }

    probability *= exp(-total_anomalies / 100000.0); // Decay function to reduce probability as anomalies increase

    return probability;
}

int main() {
    srand(time(NULL)); // Seed random number generator

    InputData data;

    printf("Enter number of UFO sightings: ");
    scanf("%lf", &data.ufo_sightings);

    printf("Enter number of abductions: ");
    scanf("%lf", &data.abductions);

    printf("Enter number of crop circles: ");
    scanf("%lf", &data.crop_circles);

    printf("Enter number of animal mutilations: ");
    scanf("%lf", &data.animal_mutilations);

    printf("Enter number of unexplained phenomena: ");
    scanf("%lf", &data.unexplained_phenomena);

    double probability = calculate_probability(data);

    printf("Alien invasion probability: %.6f\n", probability);

    return 0;
}