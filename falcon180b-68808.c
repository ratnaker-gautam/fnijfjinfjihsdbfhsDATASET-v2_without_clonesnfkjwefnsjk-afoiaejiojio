//Falcon-180B DATASET v1.0 Category: Word Count Tool ; Style: romantic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX 10000

struct wordcount{
    char word[50];
    int count;
};

void swap(struct wordcount* a, struct wordcount* b){
    char temp[50];
    int tempcount;
    
    strcpy(temp,a->word);
    tempcount = a->count;
    
    strcpy(a->word,b->word);
    a->count = b->count;
    
    strcpy(b->word,temp);
    b->count = tempcount;
}

int compare(const void* a, const void* b){
    struct wordcount* aa = (struct wordcount*)a;
    struct wordcount* bb = (struct wordcount*)b;
    
    if(aa->count > bb->count)
        return -1;
    else if(aa->count < bb->count)
        return 1;
    else
        return 0;
}

int main(){
    FILE* fp;
    char ch;
    int i=0,j=0,k=0;
    struct wordcount arr[MAX];
    
    fp = fopen("input.txt","r");
    
    if(fp == NULL){
        printf("Error opening file\n");
        exit(1);
    }
    
    while((ch = fgetc(fp))!= EOF){
        if(isalpha(ch)){
            arr[i].word[j++] = ch;
        }
        else{
            arr[i].word[j] = '\0';
            j = 0;
            i++;
        }
    }
    
    fclose(fp);
    
    qsort(arr,i,sizeof(struct wordcount),compare);
    
    printf("Sorted words according to frequency:\n");
    
    for(k=0;k<i;k++){
        printf("%s : %d\n",arr[k].word,arr[k].count);
    }
    
    return 0;
}