//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: safe
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#define MAX 100

struct point{
    int x;
    int y;
};

void swap(struct point *a, struct point *b){
    struct point temp;
    temp.x=a->x;
    temp.y=a->y;
    a->x=b->x;
    a->y=b->y;
    b->x=temp.x;
    b->y=temp.y;
}

int distance(struct point a, struct point b){
    return sqrt(pow(a.x-b.x,2)+pow(a.y-b.y,2));
}

void kmeans(struct point data[], int k, int clusters[], int size){
    int i,j;
    for(i=0;i<k;i++){
        clusters[i]=i;
        for(j=0;j<size;j++){
            if(distance(data[j],data[clusters[i]])>distance(data[j],data[0]))
                clusters[i]=j;
        }
    }
    for(i=0;i<size;i++){
        if(clusters[i]!=i){
            swap(&data[i],&data[clusters[i]]);
            swap(clusters[i],clusters[0]);
        }
    }
}

void main(){
    int i,j,n,k=2;
    struct point data[MAX];
    printf("Enter the number of points: ");
    scanf("%d",&n);
    printf("Enter the coordinates of the points:\n");
    for(i=0;i<n;i++){
        scanf("%d %d",&data[i].x,&data[i].y);
    }
    int clusters[n];
    kmeans(data,k,clusters,n);
    printf("The clusters are:\n");
    for(i=0;i<k;i++){
        printf("Cluster %d: ",i);
        for(j=0;j<n;j++){
            if(clusters[j]==i){
                printf("%d ",data[j].x);
            }
        }
        printf("\n");
    }
}