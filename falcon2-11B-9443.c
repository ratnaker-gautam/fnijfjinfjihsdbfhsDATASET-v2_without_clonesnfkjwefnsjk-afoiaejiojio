//Falcon2-11B DATASET v1.0 Category: Percolation Simulator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to check if a site is occupied
int isOccupied(int site) {
    return rand() % 2 == 1;
}

// Function to update the occupation status of a site
void updateSite(int site) {
    int occupied = isOccupied(site);
    if (occupied) {
        printf("Occupied site %d updated to empty.\n", site);
    } else {
        printf("Empty site %d updated to occupied.\n", site);
    }
}

// Function to check if a site is connected to an occupied site
int isConnected(int site) {
    return isOccupied(site) || isOccupied(site - 1) || isOccupied(site + 1) || isOccupied(site - 2) || isOccupied(site + 2);
}

// Function to simulate percolation
void simulatePercolation(int numSites) {
    int sites[numSites];
    int occupiedSites = 0;

    // Initialize sites
    for (int i = 0; i < numSites; i++) {
        sites[i] = rand() % 2 == 1? 1 : 0;
    }

    // Update occupation status of sites
    for (int i = 0; i < numSites; i++) {
        if (isOccupied(sites[i])) {
            occupiedSites++;
        }
        updateSite(sites[i]);
    }

    // Check if any occupied sites are connected
    for (int i = 0; i < numSites; i++) {
        if (isConnected(sites[i])) {
            printf("Connected site %d found.\n", sites[i]);
            updateSite(sites[i]);
        }
    }

    // Print final occupation status of sites
    for (int i = 0; i < numSites; i++) {
        if (isOccupied(sites[i])) {
            printf("Occupied site %d.\n", sites[i]);
        } else {
            printf("Empty site %d.\n", sites[i]);
        }
    }

    // Print number of occupied sites
    printf("Number of occupied sites: %d\n", occupiedSites);
}

int main() {
    int numSites = 100;
    srand(time(NULL));
    simulatePercolation(numSites);
    return 0;
}