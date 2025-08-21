//Falcon-180B DATASET v1.0 Category: Password management ; Style: beginner-friendly
#include<stdio.h>
#include<string.h>
#include<stdlib.h>

#define MAX_USERS 100

struct User{
    char username[20];
    char password[20];
};

void createUser(struct User *user){
    printf("Enter username: ");
    scanf("%s", user->username);
    printf("Enter password: ");
    scanf("%s", user->password);
    printf("User created successfully!\n");
}

void login(struct User *user, char *username, char *password){
    int i;
    for(i=0; i<MAX_USERS; i++){
        if(strcmp(user[i].username, username)==0 && strcmp(user[i].password, password)==0){
            printf("Login successful!\n");
            return;
        }
    }
    printf("Login failed!\n");
}

int main(){
    struct User user[MAX_USERS];
    int i, choice;

    for(i=0; i<MAX_USERS; i++){
        strcpy(user[i].username, "");
        strcpy(user[i].password, "");
    }

    while(1){
        printf("1. Create user\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice){
            case 1:
                printf("Enter number of users to create: ");
                scanf("%d", &i);
                while(i>0){
                    createUser(&user[i-1]);
                    i--;
                }
                break;
            case 2:
                printf("Enter username: ");
                scanf("%s", user[0].username);
                printf("Enter password: ");
                scanf("%s", user[0].password);
                login(user, user[0].username, user[0].password);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice! Try again.\n");
        }
    }

    return 0;
}