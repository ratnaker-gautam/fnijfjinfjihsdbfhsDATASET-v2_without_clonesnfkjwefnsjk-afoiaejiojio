//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <string.h>

struct Case {
    char title[100];
    char description[200];
    double latitude;
    double longitude;
};

void print_case(struct Case detective_case) {
    printf("Case Title: %s\n", detective_case.title);
    printf("Description: %s\n", detective_case.description);
    printf("Location: (%.2f, %.2f)\n\n", detective_case.latitude, detective_case.longitude);
}

double calculate_distance(double lat1, double lon1, double lat2, double lon2) {
    const double R = 6371.0; // Radius of the Earth in kilometers
    double d_lat = (lat2 - lat1) * M_PI / 180;
    double d_lon = (lon2 - lon1) * M_PI / 180;

    lat1 = lat1 * M_PI / 180;
    lat2 = lat2 * M_PI / 180;

    double a = sin(d_lat / 2) * sin(d_lat / 2) +
               cos(lat1) * cos(lat2) * 
               sin(d_lon / 2) * sin(d_lon / 2);
    double c = 2 * atan2(sqrt(a), sqrt(1 - a));

    return R * c; // Distance in kilometers
}

bool is_case_solved(struct Case detective_case) {
    // Analyzing the description for keywords typical of a solved case
    char *resolved_keywords[] = {"solved", "captured", "arrested", "discovered", "concluded"};
    for (int i = 0; i < 5; i++) {
        if (strstr(detective_case.description, resolved_keywords[i]) != NULL) {
            return true;
        }
    }
    return false;
}

int main() {
    struct Case cases[3];

    // Create a few intriguing cases
    strcpy(cases[0].title, "The Mystery of the Missing Emerald");
    strcpy(cases[0].description, "A precious emerald was stolen, but it was later discovered in the drawer, safely hidden. Case solved.");
    cases[0].latitude = 51.5074;
    cases[0].longitude = -0.1278;

    strcpy(cases[1].title, "The Enigma of the Dark Alley");
    strcpy(cases[1].description, "A mystery of a shadowy figure; not a sighting to date. The case remains unsolved.");
    cases[1].latitude = 51.5134;
    cases[1].longitude = -0.0925;

    strcpy(cases[2].title, "The Disappearance of the Silver Spoon");
    strcpy(cases[2].description, "The spoon was captured back in the hands of an old friend after an afternoon tea. Case solved.");
    cases[2].latitude = 51.5153;
    cases[2].longitude = -0.0923;

    // Print all cases
    printf("Sherlock Holmes Case Log:\n\n");
    for (int i = 0; i < 3; i++) {
        print_case(cases[i]);
    }

    // Calculate distance between two cases
    double distance = calculate_distance(cases[0].latitude, cases[0].longitude, cases[1].latitude, cases[1].longitude);
    printf("Distance between '%s' and '%s': %.2f km\n", cases[0].title, cases[1].title, distance);
    
    // Check if cases are solved
    for (int i = 0; i < 3; i++) {
        if (is_case_solved(cases[i])) {
            printf("The case '%s' is solved!\n", cases[i].title);
        } else {
            printf("The case '%s' is still unsolved.\n", cases[i].title);
        }
    }

    return 0;
}