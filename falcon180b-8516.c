//Falcon-180B DATASET v1.0 Category: Educational ; Style: random
#include<stdio.h>
#include<stdlib.h>
#include<time.h>

struct node{
    int data;
    struct node *next;
};

void add_end(struct node** head, int data){
    struct node* new_node = (struct node*)malloc(sizeof(struct node));
    new_node->data = data;
    new_node->next = NULL;
    
    if(*head == NULL){
        *head = new_node;
        return;
    }
    
    struct node* temp = *head;
    while(temp->next!= NULL){
        temp = temp->next;
    }
    temp->next = new_node;
}

void delete_node(struct node** head, int key){
    struct node* temp = *head;
    struct node* prev = NULL;
    
    if(temp!= NULL && temp->data == key){
        *head = temp->next;
        free(temp);
        return;
    }
    
    while(temp!= NULL && temp->data!= key){
        prev = temp;
        temp = temp->next;
    }
    
    if(temp == NULL){
        return;
    }
    
    prev->next = temp->next;
    free(temp);
}

void search_node(struct node* head, int key){
    struct node* temp = head;
    while(temp!= NULL){
        if(temp->data == key){
            printf("Node found!\n");
            return;
        }
        temp = temp->next;
    }
    printf("Node not found.\n");
}

void print_list(struct node* head){
    struct node* temp = head;
    while(temp!= NULL){
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main(){
    srand(time(0));
    int choice;
    
    struct node* head = NULL;
    do{
        printf("1. Add node\n2. Delete node\n3. Search node\n4. Print list\n5. Exit\n");
        scanf("%d", &choice);
        
        switch(choice){
            case 1:
                int data;
                printf("Enter data: ");
                scanf("%d", &data);
                add_end(&head, data);
                break;
            case 2:
                int key;
                printf("Enter key: ");
                scanf("%d", &key);
                delete_node(&head, key);
                break;
            case 3:
                int search_key;
                printf("Enter search key: ");
                scanf("%d", &search_key);
                search_node(head, search_key);
                break;
            case 4:
                printf("List: ");
                print_list(head);
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    }while(choice!= 5);
    
    return 0;
}