//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX_PLAYERS 100
#define MAX_CLUSTERS 10

typedef struct {
    int id;
    double x;
    double y;
} Player;

typedef struct {
    double x;
    double y;
} Cluster;

void initializePlayers(Player players[], int numPlayers) {
    srand(time(NULL));
    for (int i = 0; i < numPlayers; i++) {
        players[i].id = i + 1;
        players[i].x = (rand() % 100) / 1.0; // Random x coordinate (0-100)
        players[i].y = (rand() % 100) / 1.0; // Random y coordinate (0-100)
    }
}

void initializeClusters(Cluster clusters[], int numClusters) {
    srand(time(NULL));
    for (int i = 0; i < numClusters; i++) {
        clusters[i].x = (rand() % 100) / 1.0;
        clusters[i].y = (rand() % 100) / 1.0;
    }
}

double calculateDistance(Player player, Cluster cluster) {
    return sqrt(pow(player.x - cluster.x, 2) + pow(player.y - cluster.y, 2));
}

int assignToClosestCluster(Player player, Cluster clusters[], int numClusters) {
    int closestClusterIndex = 0;
    double minDistance = calculateDistance(player, clusters[0]);

    for (int i = 1; i < numClusters; i++) {
        double distance = calculateDistance(player, clusters[i]);
        if (distance < minDistance) {
            minDistance = distance;
            closestClusterIndex = i;
        }
    }
    return closestClusterIndex;
}

void updateClusters(Player players[], int numPlayers, Cluster clusters[], int numClusters) {
    double *sumX = (double *)calloc(numClusters, sizeof(double));
    double *sumY = (double *)calloc(numClusters, sizeof(double));
    int *count = (int *)calloc(numClusters, sizeof(int));

    for (int i = 0; i < numPlayers; i++) {
        int clusterIndex = assignToClosestCluster(players[i], clusters, numClusters);
        sumX[clusterIndex] += players[i].x;
        sumY[clusterIndex] += players[i].y;
        count[clusterIndex]++;
    }

    for (int i = 0; i < numClusters; i++) {
        if (count[i] > 0) {
            clusters[i].x = sumX[i] / count[i];
            clusters[i].y = sumY[i] / count[i];
        }
    }

    free(sumX);
    free(sumY);
    free(count);
}

int hasClustersChanged(Cluster oldClusters[], Cluster newClusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        if (oldClusters[i].x != newClusters[i].x || oldClusters[i].y != newClusters[i].y) {
            return 1;
        }
    }
    return 0;
}

void printPlayers(Player players[], int numPlayers) {
    for (int i = 0; i < numPlayers; i++) {
        printf("Player %d: (%.2f, %.2f)\n", players[i].id, players[i].x, players[i].y);
    }
}

void printClusters(Cluster clusters[], int numClusters) {
    for (int i = 0; i < numClusters; i++) {
        printf("Cluster %d: (%.2f, %.2f)\n", i + 1, clusters[i].x, clusters[i].y);
    }
}

int main() {
    Player players[MAX_PLAYERS];
    Cluster clusters[MAX_CLUSTERS];
    int numPlayers = 20;
    int numClusters = 5;
    
    initializePlayers(players, numPlayers);
    initializeClusters(clusters, numClusters);

    printf("Initial Players:\n");
    printPlayers(players, numPlayers);
    printf("\nInitial Clusters:\n");
    printClusters(clusters, numClusters);
    
    Cluster oldClusters[MAX_CLUSTERS];
    int iterations = 0;

    do {
        memcpy(oldClusters, clusters, sizeof(Cluster) * numClusters);
        updateClusters(players, numPlayers, clusters, numClusters);
        iterations++;
    } while (hasClustersChanged(oldClusters, clusters, numClusters) && iterations < 100);

    printf("\nFinal Clusters after %d iterations:\n", iterations);
    printClusters(clusters, numClusters);
    
    return 0;
}