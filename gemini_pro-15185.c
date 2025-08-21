//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Linus Torvalds style macros
#define BUG_ON(condition) do { if ((condition)) { printf("BUG: %s:%d: %s\n", __FILE__, __LINE__, #condition); exit(1); } } while (0)
#define UNUSED(x) (void)(x)

// Data structure for a point in 2D space
typedef struct point {
	double x;
	double y;
} point_t;

// Data structure for a cluster
typedef struct cluster {
	point_t centroid;
	int num_points;
	point_t *points;
} cluster_t;

// Function to calculate the distance between two points
double distance(point_t *p1, point_t *p2)
{
	return sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2));
}

// Function to create a new cluster
cluster_t *create_cluster(point_t *centroid)
{
	cluster_t *cluster = malloc(sizeof(cluster_t));
	BUG_ON(cluster == NULL);

	cluster->centroid = *centroid;
	cluster->num_points = 0;
	cluster->points = NULL;

	return cluster;
}

// Function to add a point to a cluster
void add_point_to_cluster(cluster_t *cluster, point_t *point)
{
	BUG_ON(cluster == NULL);
	BUG_ON(point == NULL);

	cluster->num_points++;
	cluster->points = realloc(cluster->points, sizeof(point_t) * cluster->num_points);
	BUG_ON(cluster->points == NULL);

	cluster->points[cluster->num_points - 1] = *point;
}

// Function to calculate the centroid of a cluster
void calculate_centroid(cluster_t *cluster)
{
	BUG_ON(cluster == NULL);
	BUG_ON(cluster->num_points == 0);

	double sum_x = 0;
	double sum_y = 0;
	for (int i = 0; i < cluster->num_points; i++) {
		sum_x += cluster->points[i].x;
		sum_y += cluster->points[i].y;
	}

	cluster->centroid.x = sum_x / cluster->num_points;
	cluster->centroid.y = sum_y / cluster->num_points;
}

// Function to assign a point to the nearest cluster
cluster_t *assign_point_to_nearest_cluster(point_t *point, cluster_t *clusters, int num_clusters)
{
	BUG_ON(point == NULL);
	BUG_ON(clusters == NULL);
	BUG_ON(num_clusters <= 0);

	double min_distance = INFINITY;
	cluster_t *nearest_cluster = NULL;
	for (int i = 0; i < num_clusters; i++) {
		double distance_to_cluster = distance(point, &clusters[i].centroid);
		if (distance_to_cluster < min_distance) {
			min_distance = distance_to_cluster;
			nearest_cluster = &clusters[i];
		}
	}

	return nearest_cluster;
}

// Function to perform k-means clustering
void k_means_clustering(point_t *points, int num_points, int num_clusters)
{
	BUG_ON(points == NULL);
	BUG_ON(num_points <= 0);
	BUG_ON(num_clusters <= 0);

	// Create k random clusters
	cluster_t *clusters = malloc(sizeof(cluster_t) * num_clusters);
	BUG_ON(clusters == NULL);
	for (int i = 0; i < num_clusters; i++) {
		clusters[i] = *create_cluster(&points[rand() % num_points]);
	}

	// Iterate until the clusters do not change
	int changed = 1;
	while (changed) {
		changed = 0;

		// Assign each point to the nearest cluster
		for (int i = 0; i < num_points; i++) {
			cluster_t *nearest_cluster = assign_point_to_nearest_cluster(&points[i], clusters, num_clusters);
			if (nearest_cluster != NULL) {
				add_point_to_cluster(nearest_cluster, &points[i]);
				changed = 1;
			}
		}

		// Recalculate the centroids of the clusters
		for (int i = 0; i < num_clusters; i++) {
			calculate_centroid(&clusters[i]);
		}
	}

	// Print the clusters
	for (int i = 0; i < num_clusters; i++) {
		printf("Cluster %d:\n", i);
		for (int j = 0; j < clusters[i].num_points; j++) {
			printf("  (%f, %f)\n", clusters[i].points[j].x, clusters[i].points[j].y);
		}
	}

	// Free the memory used by the clusters
	for (int i = 0; i < num_clusters; i++) {
		free(clusters[i].points);
		free(&clusters[i]);
	}
	free(clusters);
}

// Main function
int main(int argc, char **argv)
{
	// Check the number of arguments
	if (argc != 4) {
		printf("Usage: %s <num_points> <num_clusters> <input_file>\n", argv[0]);
		return 1;
	}

	// Parse the arguments
	int num_points = atoi(argv[1]);
	int num_clusters = atoi(argv[2]);
	char *input_file = argv[3];

	// Read the points from the input file
	FILE *input = fopen(input_file, "r");
	BUG_ON(input == NULL);

	point_t *points = malloc(sizeof(point_t) * num_points);
	BUG_ON(points == NULL);

	for (int i = 0; i < num_points; i++) {
		fscanf(input, "%lf %lf", &points[i].x, &points[i].y);
	}

	fclose(input);

	// Perform k-means clustering
	k_means_clustering(points, num_points, num_clusters);

	// Free the memory used by the points
	free(points);

	return 0;
}