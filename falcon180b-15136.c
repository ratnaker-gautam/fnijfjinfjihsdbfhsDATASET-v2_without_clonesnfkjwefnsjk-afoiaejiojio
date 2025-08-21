//Falcon-180B DATASET v1.0 Category: Electronic Voting System ; Style: Ada Lovelace
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX_VOTERS 10
#define MAX_CANDIDATES 5
#define MAX_VOTES 2

typedef struct{
    char name[30];
    int votes[MAX_CANDIDATES];
}Voter;

typedef struct{
    char name[30];
    int votes;
}Candidate;

Voter voters[MAX_VOTERS];
Candidate candidates[MAX_CANDIDATES];

void initialize(){
    for(int i=0;i<MAX_VOTERS;i++){
        strcpy(voters[i].name,"");
        for(int j=0;j<MAX_CANDIDATES;j++){
            voters[i].votes[j]=0;
        }
    }
    for(int i=0;i<MAX_CANDIDATES;i++){
        strcpy(candidates[i].name,"");
        candidates[i].votes=0;
    }
}

void add_candidate(){
    int c=0;
    for(int i=0;i<MAX_CANDIDATES;i++){
        if(candidates[i].name[0]=='\0'){
            strcpy(candidates[i].name,candidates[c].name);
            candidates[i].votes=candidates[c].votes;
            strcpy(candidates[c].name,"");
            candidates[c].votes=0;
            return;
        }
        c++;
    }
    printf("Maximum number of candidates reached.\n");
}

void vote(){
    char name[30];
    printf("Enter your name: ");
    scanf("%s",name);
    for(int i=0;i<MAX_VOTERS;i++){
        if(strcmp(name,voters[i].name)==0){
            printf("You have already voted.\n");
            return;
        }
    }
    for(int i=0;i<MAX_VOTERS;i++){
        if(strcmp(name,"")==0){
            strcpy(voters[i].name,name);
            printf("You have successfully voted.\n");
            return;
        }
    }
    printf("Maximum number of voters reached.\n");
}

void display_votes(){
    printf("Votes:\n");
    for(int i=0;i<MAX_CANDIDATES;i++){
        printf("Candidate %d: %d votes\n",i+1,candidates[i].votes);
    }
}

int main(){
    initialize();
    int choice;
    do{
        printf("1. Add candidate\n2. Vote\n3. Display votes\n4. Exit\n");
        scanf("%d",&choice);
        switch(choice){
            case 1:
                add_candidate();
                break;
            case 2:
                vote();
                break;
            case 3:
                display_votes();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }while(choice!=4);
    return 0;
}