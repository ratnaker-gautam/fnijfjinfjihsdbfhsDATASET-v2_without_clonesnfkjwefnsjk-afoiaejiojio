//Falcon-180B DATASET v1.0 Category: Palindrome Checker ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_SIZE 10000
#define MAX_THREADS 8

char input[MAX_SIZE];
int input_size;

bool is_palindrome(char* str, int start, int end){
    while (start < end){
        if (tolower(str[start])!= tolower(str[end])){
            return false;
        }
        start++;
        end--;
    }
    return true;
}

void* palindrome_checker(void* arg){
    int start = (int) arg;
    int end = start + (MAX_SIZE / MAX_THREADS);
    while (start < end){
        if (is_palindrome(input, start, end)){
            printf("Palindrome found at position %d\n", start);
        }
        start++;
    }
    return NULL;
}

int main(){
    printf("Enter a string to check for palindromes: ");
    fgets(input, MAX_SIZE, stdin);
    input_size = strlen(input);
    
    pthread_t threads[MAX_THREADS];
    int thread_args[MAX_THREADS];
    
    for (int i = 0; i < MAX_THREADS; i++){
        thread_args[i] = i * (MAX_SIZE / MAX_THREADS);
        pthread_create(&threads[i], NULL, palindrome_checker, (void*) thread_args[i]);
    }
    
    for (int i = 0; i < MAX_THREADS; i++){
        pthread_join(threads[i], NULL);
    }
    
    return 0;
}