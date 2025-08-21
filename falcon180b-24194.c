//Falcon-180B DATASET v1.0 Category: Password management ; Style: synchronous
#include<stdio.h>
#include<string.h>
#include<stdlib.h>
#include<ctype.h>

#define MAX_USERS 100
#define MAX_PASS_LEN 50

struct User{
    char name[50];
    char pass[MAX_PASS_LEN];
    int loggedIn;
};

int main(){
    int choice, flag=0;
    char pass[MAX_PASS_LEN];
    struct User users[MAX_USERS];

    for(int i=0;i<MAX_USERS;i++){
        strcpy(users[i].name, " ");
        strcpy(users[i].pass, " ");
        users[i].loggedIn = 0;
    }

    while(1){
        printf("\n\n1. Create Account\n2. Login\n3. Exit\n");
        scanf("%d",&choice);

        switch(choice){
            case 1:
                flag=0;
                printf("Enter username: ");
                scanf("%s", users[flag].name);
                printf("Enter password: ");
                scanf("%s", users[flag].pass);
                printf("Account created successfully!\n");
                break;

            case 2:
                printf("Enter username: ");
                scanf("%s", pass);
                printf("Enter password: ");
                scanf("%s", pass);

                for(int i=0;i<MAX_USERS;i++){
                    if(strcmp(users[i].name, pass)==0 && strcmp(users[i].pass, pass)==0){
                        printf("Login successful!\n");
                        users[i].loggedIn = 1;
                        break;
                    }
                }

                if(flag==0){
                    printf("User not found.\n");
                }

                break;

            case 3:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}