//Falcon-180B DATASET v1.0 Category: Recursive ; Style: creative
#include<stdio.h>
#include<stdlib.h>
#include<math.h>

#define N 1000

int arr[N];
int count=0;

void printArray(int n){
    for(int i=0;i<n;i++){
        printf("%d ",arr[i]);
    }
    printf("\n");
}

int partition(int low,int high){
    int pivot=arr[high];
    int i=low-1;
    for(int j=low;j<high;j++){
        if(arr[j]<pivot){
            i++;
            int temp=arr[i];
            arr[i]=arr[j];
            arr[j]=temp;
        }
    }
    int temp=arr[i+1];
    arr[i+1]=arr[high];
    arr[high]=temp;
    return i+1;
}

void quickSort(int low,int high){
    if(low<high){
        int pi=partition(low,high);
        quickSort(low,pi-1);
        quickSort(pi+1,high);
    }
}

void permute(int n){
    if(n==1){
        printf("%d ",arr[0]);
        return;
    }
    for(int i=0;i<n;i++){
        int j=rand()%n;
        int temp=arr[i];
        arr[i]=arr[j];
        arr[j]=temp;
    }
    printArray(n);
}

void generateRandomArray(){
    for(int i=0;i<N;i++){
        arr[i]=rand()%N;
    }
    printArray(N);
}

int main(){
    generateRandomArray();
    printf("Enter the number of permutations to generate: ");
    int n;
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        permute(N);
        printf("\n");
    }
    return 0;
}