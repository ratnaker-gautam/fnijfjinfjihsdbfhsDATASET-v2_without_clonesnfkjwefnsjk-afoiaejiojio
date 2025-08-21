//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: peaceful
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define MAX 100

typedef struct{
    char name[50];
    char email[100];
}User;

void addUser(User *user, int *size){
    printf("Enter name: ");
    scanf("%s", user[*size].name);
    printf("Enter email: ");
    scanf("%s", user[*size].email);
    (*size)++;
}

void displayUsers(User *user, int size){
    printf("\nName\tEmail\n");
    for(int i=0; i<size; i++){
        printf("%s\t%s\n", user[i].name, user[i].email);
    }
}

void sendMail(User *user, int size, char *subject, char *body){
    for(int i=0; i<size; i++){
        printf("Sending mail to %s (%s)\n", user[i].name, user[i].email);
    }
}

int main(){
    User user[MAX];
    int size=0;

    while(1){
        printf("\n1. Add User\n2. Display Users\n3. Send Mail\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch(choice){
            case 1:
                if(size==MAX){
                    printf("Maximum users reached!\n");
                }
                else{
                    addUser(user, &size);
                }
                break;

            case 2:
                if(size==0){
                    printf("No users added yet!\n");
                }
                else{
                    displayUsers(user, size);
                }
                break;

            case 3:
                char subject[100], body[200];
                printf("Enter subject: ");
                scanf("%s", subject);
                printf("Enter body: ");
                scanf("%s", body);
                sendMail(user, size, subject, body);
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid choice!\n");
        }
    }

    return 0;
}