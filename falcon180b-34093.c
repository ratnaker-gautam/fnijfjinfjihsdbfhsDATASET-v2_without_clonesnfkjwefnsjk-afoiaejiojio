//Falcon-180B DATASET v1.0 Category: Educational ; Style: complete
#include<stdio.h>
#include<stdlib.h>
#include<string.h>

struct student{
    char name[50];
    int rollno;
    float marks;
};

void main(){
    struct student s[5];
    int i,n;
    char ch;

    printf("Enter the number of students: ");
    scanf("%d",&n);

    for(i=0;i<n;i++){
        printf("Enter the name of student %d: ",i+1);
        scanf("%s",s[i].name);
        printf("Enter the roll number of student %s: ",s[i].name);
        scanf("%d",&s[i].rollno);
        printf("Enter the marks of student %s: ",s[i].name);
        scanf("%f",&s[i].marks);
    }

    printf("Enter the minimum marks required to pass: ");
    scanf("%f",&ch);

    for(i=0;i<n;i++){
        if(s[i].marks>=ch){
            printf("%s has passed with %.2f marks.\n",s[i].name,s[i].marks);
        }
        else{
            printf("%s has failed with %.2f marks.\n",s[i].name,s[i].marks);
        }
    }

    printf("Do you want to sort the students by name? (y/n): ");
    scanf(" %c",&ch);

    if(ch=='y' || ch=='Y'){
        for(i=0;i<n-1;i++){
            for(int j=0;j<n-i-1;j++){
                if(strcmp(s[j].name,s[j+1].name)>0){
                    struct student temp=s[j];
                    s[j]=s[j+1];
                    s[j+1]=temp;
                }
            }
        }
        printf("Sorted by name:\n");
        for(i=0;i<n;i++){
            printf("%s - %d - %.2f\n",s[i].name,s[i].rollno,s[i].marks);
        }
    }

    printf("Do you want to sort the students by marks? (y/n): ");
    scanf(" %c",&ch);

    if(ch=='y' || ch=='Y'){
        for(i=0;i<n-1;i++){
            for(int j=0;j<n-i-1;j++){
                if(s[j].marks>s[j+1].marks){
                    struct student temp=s[j];
                    s[j]=s[j+1];
                    s[j+1]=temp;
                }
            }
        }
        printf("Sorted by marks:\n");
        for(i=0;i<n;i++){
            printf("%s - %d - %.2f\n",s[i].name,s[i].rollno,s[i].marks);
        }
    }

    return 0;
}