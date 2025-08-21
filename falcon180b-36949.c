//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: surrealist
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

#define MAX 1000

int arr[MAX];
int search_val;

void generate_array() {
    srand(time(0));
    int i;
    for(i=0;i<MAX;i++) {
        arr[i] = rand()%100;
    }
}

void print_array() {
    int i;
    for(i=0;i<MAX;i++) {
        printf("%d ",arr[i]);
    }
    printf("\n");
}

int linear_search(int arr[], int n, int val) {
    int i;
    for(i=0;i<n;i++) {
        if(arr[i] == val) {
            return i;
        }
    }
    return -1;
}

int binary_search(int arr[], int n, int val) {
    int left = 0;
    int right = n-1;
    int mid;
    while(left <= right) {
        mid = left + (right-left)/2;
        if(arr[mid] == val) {
            return mid;
        }
        else if(arr[mid] < val) {
            left = mid+1;
        }
        else {
            right = mid-1;
        }
    }
    return -1;
}

int main() {
    generate_array();
    printf("Initial Array:\n");
    print_array();
    int choice;
    printf("\nEnter 1 for Linear Search and 2 for Binary Search: ");
    scanf("%d",&choice);
    if(choice == 1) {
        printf("\nEnter the value to search: ");
        scanf("%d",&search_val);
        int result = linear_search(arr,MAX,search_val);
        if(result == -1) {
            printf("\nValue not found in array.\n");
        }
        else {
            printf("\nValue found at index %d.\n",result);
        }
    }
    else if(choice == 2) {
        printf("\nEnter the value to search: ");
        scanf("%d",&search_val);
        int result = binary_search(arr,MAX,search_val);
        if(result == -1) {
            printf("\nValue not found in array.\n");
        }
        else {
            printf("\nValue found at index %d.\n",result);
        }
    }
    else {
        printf("\nInvalid choice.\n");
    }
    return 0;
}