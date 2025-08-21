//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX 100

typedef struct{
    int data;
    int cluster;
}data;

void swap(data* a, data* b){
    data temp = *a;
    *a = *b;
    *b = temp;
}

int euclidean(data a, data b){
    return sqrt(pow(a.data - b.data, 2));
}

void kmeans(data dataset[], int k, int clusters[], int iterations){
    int i, j;
    data centroid[k];
    for(i = 0; i < k; i++){
        centroid[i] = dataset[rand() % MAX];
        clusters[i] = i;
    }
    for(i = 0; i < iterations; i++){
        for(j = 0; j < MAX; j++){
            int min_distance = MAX;
            int min_index = -1;
            for(int c = 0; c < k; c++){
                int distance = euclidean(dataset[j], centroid[c]);
                if(distance < min_distance){
                    min_distance = distance;
                    min_index = c;
                }
            }
            if(min_index!= clusters[j]){
                swap(&dataset[j], &dataset[clusters[min_index]]);
                swap(&clusters[j], &clusters[min_index]);
            }
        }
    }
}

void printdataset(data dataset[], int size){
    for(int i = 0; i < size; i++){
        printf("%d ", dataset[i].data);
    }
    printf("\n");
}

int main(){
    srand(time(NULL));
    data dataset[MAX] = {
        {1},
        {2},
        {3},
        {4},
        {5},
        {6},
        {7},
        {8},
        {9},
        {10}
    };
    int clusters[MAX];
    kmeans(dataset, 2, clusters, 100);
    printf("Clusters:\n");
    for(int i = 0; i < MAX; i++){
        printf("%d ", clusters[i]);
    }
    printf("\n");
    return 0;
}