//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PLAYERS 100
#define MAX_CLUSTERS 10

typedef struct {
    float x; // X coordinate
    float y; // Y coordinate
    int cluster_id; // Assigned cluster ID
} Player;

typedef struct {
    float center_x; // X coordinate of the cluster center
    float center_y; // Y coordinate of the cluster center
    int count; // Number of players in the cluster
} Cluster;

void initialize_players(Player players[], int num_players) {
    srand(time(NULL));
    for (int i = 0; i < num_players; i++) {
        players[i].x = (float)(rand() % 100); // Random x position
        players[i].y = (float)(rand() % 100); // Random y position
        players[i].cluster_id = -1; // Not assigned to any cluster
    }
}

float distance(Player p, Cluster c) {
    return sqrt(pow(p.x - c.center_x, 2) + pow(p.y - c.center_y, 2));
}

void assign_clusters(Player players[], Cluster clusters[], int num_players, int num_clusters) {
    for (int i = 0; i < num_players; i++) {
        float min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < num_clusters; j++) {
            float dist = distance(players[i], clusters[j]);
            if (dist < min_distance) {
                min_distance = dist;
                cluster_index = j;
            }
        }
        players[i].cluster_id = cluster_index;
        clusters[cluster_index].count++;
    }
}

void update_clusters(Player players[], Cluster clusters[], int num_players, int num_clusters) {
    for (int j = 0; j < num_clusters; j++) {
        float sum_x = 0, sum_y = 0;
        clusters[j].count = 0; // Reset count for new calculation

        for (int i = 0; i < num_players; i++) {
            if (players[i].cluster_id == j) {
                sum_x += players[i].x;
                sum_y += players[i].y;
                clusters[j].count++;
            }
        }

        if (clusters[j].count > 0) {
            clusters[j].center_x = sum_x / clusters[j].count;
            clusters[j].center_y = sum_y / clusters[j].count;
        }
    }
}

int main() {
    Player players[MAX_PLAYERS];
    Cluster clusters[MAX_CLUSTERS];
    int num_players, num_clusters;

    printf("Enter the number of players (max %d): ", MAX_PLAYERS);
    scanf("%d", &num_players);
    if (num_players > MAX_PLAYERS) {
        printf("Max players allowed is %d\n", MAX_PLAYERS);
        return 1;
    }

    printf("Enter the number of clusters (max %d): ", MAX_CLUSTERS);
    scanf("%d", &num_clusters);
    if (num_clusters > MAX_CLUSTERS) {
        printf("Max clusters allowed is %d\n", MAX_CLUSTERS);
        return 1;
    }

    initialize_players(players, num_players);

    // Initialize clusters randomly
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].center_x = (float)(rand() % 100);
        clusters[j].center_y = (float)(rand() % 100);
        clusters[j].count = 0;
    }

    int has_changed;
    do {
        has_changed = 0;
        assign_clusters(players, clusters, num_players, num_clusters);

        // Check if cluster assignment changed
        for (int i = 0; i < num_players; i++) {
            int old_cluster = players[i].cluster_id;
            float min_distance = INFINITY;
            int new_cluster = old_cluster;

            for (int j = 0; j < num_clusters; j++) {
                float dist = distance(players[i], clusters[j]);
                if (dist < min_distance) {
                    min_distance = dist;
                    new_cluster = j;
                }
            }

            if (new_cluster != old_cluster) {
                has_changed = 1;
                players[i].cluster_id = new_cluster;
            }
        }

        update_clusters(players, clusters, num_players, num_clusters);
    } while (has_changed);

    printf("\nPlayer Positions and their Clusters:\n");
    for (int i = 0; i < num_players; i++) {
        printf("Player %d: (%.2f, %.2f) - Cluster %d\n", i + 1, players[i].x, players[i].y, players[i].cluster_id + 1);
    }

    printf("\nCluster Centers:\n");
    for (int j = 0; j < num_clusters; j++) {
        printf("Cluster %d: Center (%.2f, %.2f), Count %d\n", j + 1, clusters[j].center_x, clusters[j].center_y, clusters[j].count);
    }

    return 0;
}