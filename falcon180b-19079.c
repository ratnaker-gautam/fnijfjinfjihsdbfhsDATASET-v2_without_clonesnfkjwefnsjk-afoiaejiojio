//Falcon-180B DATASET v1.0 Category: Hotel Management System ; Style: systematic
#include<stdio.h>
#include<string.h>

struct Room
{
    int room_number;
    char room_type[30];
    float rate;
    int status;
};

struct Customer
{
    char name[50];
    int age;
    char gender[10];
    char address[100];
    char phone_number[15];
    char email[50];
    int id;
};

struct Booking
{
    int booking_id;
    int room_number;
    char check_in_date[20];
    char check_out_date[20];
    int no_of_days;
    float total_cost;
    int status;
};

struct Menu
{
    char dish_name[50];
    float price;
};

int main()
{
    FILE *fp;
    fp=fopen("customer.txt","a+");
    if(fp==NULL)
    {
        printf("File not found\n");
        exit(0);
    }
    rewind(fp);
    char ch;
    while((ch=fgetc(fp))!=EOF)
    {
        printf("%c",ch);
    }
    fclose(fp);
    return 0;
}