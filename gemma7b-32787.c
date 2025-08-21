//Gemma-7B DATASET v1.0 Category: Data mining ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

void main()
{
    char **data = NULL;
    int **graph = NULL;
    int i, j, k, l, num_actors, num_scenes, scene_length;

    // Allocate memory for data and graph
    data = (char **)malloc(MAX * sizeof(char *));
    graph = (int **)malloc(MAX * sizeof(int *));

    // Read data from file
    FILE *fp = fopen("romeo_and_juliet.txt", "r");
    fscanf(fp, "Number of actors: %d\n", &num_actors);
    fscanf(fp, "Number of scenes: %d\n", &num_scenes);
    scene_length = 0;
    for (i = 0; i < num_scenes; i++)
    {
        fscanf(fp, "Scene length: %d\n", &scene_length);
        data[i] = (char *)malloc(scene_length * sizeof(char));
        fscanf(fp, "%s", data[i]);
    }
    fclose(fp);

    // Create graph
    for (i = 0; i < num_actors; i++)
    {
        graph[i] = (int *)malloc(num_scenes * sizeof(int));
        for (j = 0; j < num_scenes; j++)
        {
            graph[i][j] = 0;
        }
    }

    // Analyze data
    for (i = 0; i < num_scenes; i++)
    {
        for (j = 0; j < scene_length; j++)
        {
            char *actor = data[i][j];
            int scene_num = i;
            for (k = 0; k < num_actors; k++)
            {
                if (strcmp(actor, graph[k][scene_num]) == 0)
                {
                    graph[k][scene_num]++;
                }
            }
        }
    }

    // Print results
    for (i = 0; i < num_actors; i++)
    {
        for (j = 0; j < num_scenes; j++)
        {
            printf("%d ", graph[i][j]);
        }
        printf("\n");
    }

    // Free memory
    for (i = 0; i < num_scenes; i++)
    {
        free(data[i]);
    }
    free(data);
    for (i = 0; i < num_actors; i++)
    {
        free(graph[i]);
    }
    free(graph);

    return 0;
}