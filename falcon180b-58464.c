//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: unmistakable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<math.h>
#include<time.h>
#include<limits.h>

typedef struct{
    int id;
    char name[30];
    int size;
    int start;
    int end;
    int duration;
}process;

void swap(process* a, process* b){
    process temp = *a;
    *a = *b;
    *b = temp;
}

int partition(process arr[], int low, int high){
    process pivot = arr[high];
    int i = low - 1;

    for(int j = low; j <= high - 1; j++){
        if(arr[j].duration <= pivot.duration){
            i++;
            swap(arr + i, arr + j);
        }
    }
    swap(arr + i + 1, arr + high);
    return i + 1;
}

void quick_sort(process arr[], int low, int high){
    if(low < high){
        int pi = partition(arr, low, high);

        quick_sort(arr, low, pi - 1);
        quick_sort(arr, pi + 1, high);
    }
}

int main(){
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    process arr[n];

    for(int i = 0; i < n; i++){
        printf("Enter the details of process %d:\n", i+1);
        printf("ID: ");
        scanf("%d", &arr[i].id);
        printf("Name: ");
        scanf("%s", arr[i].name);
        printf("Size: ");
        scanf("%d", &arr[i].size);
        printf("Start time: ");
        scanf("%d", &arr[i].start);
        printf("End time: ");
        scanf("%d", &arr[i].end);
        arr[i].duration = arr[i].end - arr[i].start;
    }

    quick_sort(arr, 0, n-1);

    printf("\nProcess ID\tProcess Name\tSize\tStart Time\tEnd Time\tDuration\n");

    for(int i = 0; i < n; i++){
        printf("%d\t%s\t%d\t%d\t%d\t%d\n", arr[i].id, arr[i].name, arr[i].size, arr[i].start, arr[i].end, arr[i].duration);
    }

    return 0;
}