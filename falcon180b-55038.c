//Falcon-180B DATASET v1.0 Category: Sorting ; Style: innovative
#include<stdio.h>
#include<stdlib.h>

typedef struct{
    int* arr;
    int size;
    int (*compare)(const void*, const void*);
}SortingData;

void swap(void* a, void* b, int size){
    char* temp = (char*)a;
    while(size--){
        char t = *temp;
        *temp = *(temp+size);
        *(temp+size) = t;
        temp += size;
    }
}

int compareInts(const void* a, const void* b){
    return *(int*)a - *(int*)b;
}

void insertionSort(SortingData* data){
    int i;
    int* arr = data->arr;
    int size = data->size;
    for(i=1;i<size;i++){
        int key = arr[i];
        int j = i-1;
        while(j>=0 && data->compare(arr+j,arr+i) > 0){
            swap(arr+j,arr+i,sizeof(int));
            j--;
        }
        arr[i] = key;
    }
}

int main(){
    int arr[] = {3,1,4,1,5,9,2,6,5,3,5};
    int size = sizeof(arr)/sizeof(arr[0]);
    SortingData data;
    data.arr = arr;
    data.size = size;
    data.compare = compareInts;
    insertionSort(&data);
    for(int i=0;i<size;i++){
        printf("%d ",arr[i]);
    }
    return 0;
}