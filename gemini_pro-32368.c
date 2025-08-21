//GEMINI-pro DATASET v1.0 Category: Graph Coloring Problem ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// A utility function to check if the
// colored graph is safe or not
bool isSafe(int v, int graph[][100],
			int color[], int c, int V)
{
	for (int i = 0; i < V; i++)
		if (graph[v][i] && c == color[i])
			return false;
	return true;
}

// A recursive utility function
// to solve m coloring problem
bool graphColoring(int graph[][100], int m,
					int color[], int v, int V)
{
	if (v == V)
		return true;

	for (int c = 1; c <= m; c++) {
		if (isSafe(v, graph, color, c, V)) {
			color[v] = c;

			if (graphColoring(graph, m, color, v + 1, V))
				return true;

			color[v] = 0;
		}
	}

	return false;
}

// Driver Code
int main()
{
	int graph[100][100] = { 0 };
	int V = 4;
	int m = 3;

	// graph[100][100] = {
	// { 0, 1, 1, 1 },
	// { 1, 0, 1, 0 },
	// { 1, 1, 0, 1 },
	// { 1, 0, 1, 0 },
	// };

	int color[V];
	for (int i = 0; i < V; i++)
		color[i] = 0;

	if (graphColoring(graph, m, color, 0, V) == false) {
		printf("Impossible to color the graph");
		return 0;
	}

	// Print the solution
	printf("Solution exists: Following are the assigned colors \n");
	for (int i = 0; i < V; i++)
		printf(" %d ", color[i]);
	printf("\n");

	return 0;
}