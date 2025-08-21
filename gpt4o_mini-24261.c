//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define MAX_KINGDOMS 50
#define MAX_WARLORDS 100
#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    double x;
    double y;
} Warlord;

typedef struct {
    Warlord warlords[MAX_WARLORDS];
    int count;
    double centerX;
    double centerY;
} Kingdom;

void initializeKingdoms(Kingdom kingdoms[], int k) {
    for (int i = 0; i < k; i++) {
        kingdoms[i].count = 0;
        kingdoms[i].centerX = 0.0;
        kingdoms[i].centerY = 0.0;
    }
}

double calculateDistance(double x1, double y1, double x2, double y2) {
    return sqrt(pow(x1 - x2, 2) + pow(y1 - y2, 2));
}

void assignWarlordsToKingdoms(Kingdom kingdoms[], int k, Warlord warlords[], int w) {
    for (int i = 0; i < w; i++) {
        double minDistance = INFINITY;
        int assignedKingdom = -1;

        for (int j = 0; j < k; j++) {
            double distance = calculateDistance(warlords[i].x, warlords[i].y, kingdoms[j].centerX, kingdoms[j].centerY);
            if (distance < minDistance) {
                minDistance = distance;
                assignedKingdom = j;
            }
        }
        kingdoms[assignedKingdom].warlords[kingdoms[assignedKingdom].count++] = warlords[i];
    }
}

void updateKingdomCenters(Kingdom kingdoms[], int k) {
    for (int i = 0; i < k; i++) {
        double totalX = 0.0, totalY = 0.0;
        for (int j = 0; j < kingdoms[i].count; j++) {
            totalX += kingdoms[i].warlords[j].x;
            totalY += kingdoms[i].warlords[j].y;
        }
        kingdoms[i].centerX = totalX / (kingdoms[i].count + 1); // Added 1 to avoid division by zero
        kingdoms[i].centerY = totalY / (kingdoms[i].count + 1); // Added 1 to avoid division by zero
    }
}

int hasConverged(Kingdom oldKingdoms[], Kingdom newKingdoms[], int k) {
    for (int i = 0; i < k; i++) {
        if (oldKingdoms[i].centerX != newKingdoms[i].centerX || oldKingdoms[i].centerY != newKingdoms[i].centerY) {
            return 0; // Not converged
        }
    }
    return 1; // Converged
}

void runClustering(Kingdom kingdoms[], int k, Warlord warlords[], int w) {
    Kingdom oldKingdoms[MAX_KINGDOMS];
    
    // Initialize first set of kingdoms' centers
    for (int i = 0; i < k; i++) {
        kingdoms[i].centerX = warlords[i].x;
        kingdoms[i].centerY = warlords[i].y;
    }

    do {
        memcpy(oldKingdoms, kingdoms, sizeof(Kingdom) * k);
        // Clear previous assignments
        for (int i = 0; i < k; i++) {
            kingdoms[i].count = 0;
        }
        assignWarlordsToKingdoms(kingdoms, k, warlords, w);
        updateKingdomCenters(kingdoms, k);
    } while (!hasConverged(oldKingdoms, kingdoms, k));
}

int main() {
    Kingdom kingdoms[MAX_KINGDOMS];
    Warlord warlords[MAX_WARLORDS];

    // Set up warlords for the kingdom
    strcpy(warlords[0].name, "Galahad");
    warlords[0].x = 1.0; warlords[0].y = 2.0;

    strcpy(warlords[1].name, "Lancelot");
    warlords[1].x = 3.0; warlords[1].y = 6.0;

    strcpy(warlords[2].name, "Arthur");
    warlords[2].x = 5.0; warlords[2].y = 1.0;

    strcpy(warlords[3].name, "Guinevere");
    warlords[3].x = 7.0; warlords[3].y = 5.0;

    strcpy(warlords[4].name, "Merlin");
    warlords[4].x = 9.0; warlords[4].y = 4.0;

    int numberOfWarlords = 5;
    int numberOfKingdoms = 3;

    initializeKingdoms(kingdoms, numberOfKingdoms);
    runClustering(kingdoms, numberOfKingdoms, warlords, numberOfWarlords);

    printf("The Warlords have been assigned to the following Kingdoms:\n");
    for (int i = 0; i < numberOfKingdoms; i++) {
        printf("Kingdom %d Centroid: (%.2f, %.2f) - Warlords: ", i + 1, kingdoms[i].centerX, kingdoms[i].centerY);
        for (int j = 0; j < kingdoms[i].count; j++) {
            printf("%s ", kingdoms[i].warlords[j].name);
        }
        printf("\n");
    }

    return 0;
}