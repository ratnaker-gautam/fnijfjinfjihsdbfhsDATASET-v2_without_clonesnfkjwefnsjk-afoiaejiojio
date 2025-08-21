//Falcon-180B DATASET v1.0 Category: Password Strength Checker ; Style: thoughtful
#include<stdio.h>
#include<string.h>
#include<ctype.h>
#include<stdlib.h>

#define MAX_LEN 100

int main()
{
    char password[MAX_LEN];
    int i,j,length;
    printf("Enter a password: ");
    fgets(password,MAX_LEN,stdin);
    length = strlen(password);
    if(length<8)
    {
        printf("Password should be at least 8 characters long!\n");
        exit(0);
    }
    else
    {
        printf("Password Strength:\n");
        if(isalpha(password[0]))
        {
            printf("Weak: Password starts with a letter\n");
        }
        else
        {
            printf("Strong: Password does not start with a letter\n");
        }
    }
    if(isdigit(password[0]))
    {
        printf("Weak: Password starts with a digit\n");
    }
    else
    {
        printf("Strong: Password does not start with a digit\n");
    }
    if(isalpha(password[length-1]))
    {
        printf("Weak: Password ends with a letter\n");
    }
    else
    {
        printf("Strong: Password does not end with a letter\n");
    }
    if(isdigit(password[length-1]))
    {
        printf("Weak: Password ends with a digit\n");
    }
    else
    {
        printf("Strong: Password does not end with a digit\n");
    }
    for(i=0;i<length;i++)
    {
        if(isalpha(password[i]))
        {
            printf("Strong: Password contains a letter\n");
            break;
        }
    }
    if(i==length)
    {
        printf("Weak: Password does not contain a letter\n");
    }
    for(i=0;i<length;i++)
    {
        if(isdigit(password[i]))
        {
            printf("Strong: Password contains a digit\n");
            break;
        }
    }
    if(i==length)
    {
        printf("Weak: Password does not contain a digit\n");
    }
    for(i=0;i<length;i++)
    {
        if(isalpha(password[i]) || isdigit(password[i]))
        {
            continue;
        }
        else
        {
            printf("Strong: Password contains a special character\n");
            break;
        }
    }
    if(i==length)
    {
        printf("Weak: Password does not contain a special character\n");
    }
    return 0;
}