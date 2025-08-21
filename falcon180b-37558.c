//Falcon-180B DATASET v1.0 Category: Cat Language Translator ; Style: recursive
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>
#include<stdbool.h>

#define MAX 100

struct node{
    char word[MAX];
    int count;
    struct node *next;
};

struct node *start = NULL;

void insert(char str[MAX]){
    struct node *newnode = (struct node*)malloc(sizeof(struct node));
    strcpy(newnode->word, str);
    newnode->count = 1;
    newnode->next = start;
    start = newnode;
}

void search(struct node *temp, char str[MAX]){
    if(temp == NULL){
        printf("\n%s not found", str);
        return;
    }
    if(strcmp(temp->word, str) == 0){
        printf("\n%s found", str);
        return;
    }
    search(temp->next, str);
}

void delete(struct node *temp, char str[MAX]){
    if(temp == NULL){
        printf("\n%s not found", str);
        return;
    }
    if(strcmp(temp->word, str) == 0){
        struct node *newnode = temp->next;
        free(temp);
        start = newnode;
        return;
    }
    delete(temp->next, str);
}

void display(){
    struct node *temp = start;
    printf("\nWords:\n");
    while(temp!= NULL){
        printf("%s %d\n", temp->word, temp->count);
        temp = temp->next;
    }
}

int main(){
    char choice;
    do{
        printf("\nEnter your choice:\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Delete\n");
        printf("4. Display\n");
        printf("5. Exit\n");
        scanf("%c", &choice);
        switch(choice){
            case '1':
                char str[MAX];
                printf("\nEnter word to be inserted: ");
                scanf("%s", str);
                insert(str);
                break;
            case '2':
                char search_str[MAX];
                printf("\nEnter word to be searched: ");
                scanf("%s", search_str);
                search(start, search_str);
                break;
            case '3':
                char del_str[MAX];
                printf("\nEnter word to be deleted: ");
                scanf("%s", del_str);
                delete(start, del_str);
                break;
            case '4':
                display();
                break;
            case '5':
                exit(0);
            default:
                printf("\nInvalid choice");
        }
    }while(choice!= '5');
    return 0;
}