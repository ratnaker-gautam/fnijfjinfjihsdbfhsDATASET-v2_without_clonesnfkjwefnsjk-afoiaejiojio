//Falcon-180B DATASET v1.0 Category: Searching algorithm ; Style: peaceful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

struct node{
    char name[50];
    int rollno;
};

struct node* create(int count, char names[50], int rollnos[50]){
    struct node* new = (struct node*)malloc(sizeof(struct node)*count);
    for(int i=0;i<count;i++){
        strcpy(new[i].name,names[i]);
        new[i].rollno = rollnos[i];
    }
    return new;
}

void display(struct node* root, int count){
    printf("\nName\tRoll No.\n");
    for(int i=0;i<count;i++){
        printf("%s\t%d\n",root[i].name,root[i].rollno);
    }
}

void search(struct node* root, char name[50], int count){
    int flag = 0;
    for(int i=0;i<count;i++){
        if(strcmp(root[i].name,name)==0){
            printf("\nName Found!");
            flag = 1;
            break;
        }
    }
    if(flag==0){
        printf("\nName Not Found!");
    }
}

void main(){
    char names[50][50];
    int rollnos[50];
    int count;
    printf("Enter the number of students:");
    scanf("%d",&count);
    printf("\nEnter the names and roll numbers of the students:\n");
    for(int i=0;i<count;i++){
        scanf("%s %d",names[i],&rollnos[i]);
    }
    struct node* root = create(count,names,rollnos);
    int choice;
    while(1){
        printf("\n1.Display\n2.Search\n3.Exit");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                display(root,count);
                break;
            case 2:
                char name[50];
                printf("\nEnter the name to be searched:");
                scanf("%s",name);
                search(root,name,count);
                break;
            case 3:
                exit(0);
            default:
                printf("\nInvalid choice!");
        }
    }
}