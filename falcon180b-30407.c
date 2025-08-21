//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: Alan Turing
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 1000

//node structure for linked list
struct node{
    char name[50];
    char email[100];
    struct node *next;
};

struct node *head=NULL;

void addNode(char name[50],char email[100]){
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    strcpy(newnode->name,name);
    strcpy(newnode->email,email);
    newnode->next=NULL;

    if(head==NULL){
        head=newnode;
    }
    else{
        struct node *temp=head;
        while(temp->next!=NULL){
            temp=temp->next;
        }
        temp->next=newnode;
    }
}

void displayList(){
    struct node *temp=head;
    while(temp!=NULL){
        printf("%s\t%s\n",temp->name,temp->email);
        temp=temp->next;
    }
}

void searchNode(char name[50]){
    struct node *temp=head;
    while(temp!=NULL){
        if(strcmp(temp->name,name)==0){
            printf("%s\t%s\n",temp->name,temp->email);
        }
        temp=temp->next;
    }
}

void deleteNode(char name[50]){
    struct node *temp=head;
    struct node *prev=NULL;

    while(temp!=NULL){
        if(strcmp(temp->name,name)==0){
            if(prev==NULL){
                head=temp->next;
            }
            else{
                prev->next=temp->next;
            }
            free(temp);
            return;
        }
        prev=temp;
        temp=temp->next;
    }
    printf("Node not found\n");
}

int main(){
    int choice;

    do{
        printf("\n1.Add node\n2.Display list\n3.Search node\n4.Delete node\n5.Exit\n");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                char name[50],email[100];
                printf("Enter name: ");
                scanf("%s",name);
                printf("Enter email: ");
                scanf("%s",email);
                addNode(name,email);
                break;

            case 2:
                displayList();
                break;

            case 3:
                char searchName[50];
                printf("Enter name to search: ");
                scanf("%s",searchName);
                searchNode(searchName);
                break;

            case 4:
                char delName[50];
                printf("Enter name to delete: ");
                scanf("%s",delName);
                deleteNode(delName);
                break;

            case 5:
                exit(0);

            default:
                printf("Invalid choice\n");
        }
    }while(1);

    return 0;
}