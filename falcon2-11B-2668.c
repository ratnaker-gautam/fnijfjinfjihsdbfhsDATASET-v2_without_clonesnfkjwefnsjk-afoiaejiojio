//Falcon2-11B DATASET v1.0 Category: Database simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct record {
    char name[20];
    char address[50];
    char phone[20];
};

int main() {
    struct record records[10];
    
    int i;
    for (i = 0; i < 10; i++) {
        records[i].name[0] = 'A';
        records[i].name[1] = 'B';
        records[i].name[2] = 'C';
        records[i].name[3] = 'D';
        records[i].name[4] = 'E';
        records[i].name[5] = 'F';
        records[i].name[6] = 'G';
        records[i].name[7] = 'H';
        records[i].name[8] = 'I';
        records[i].name[9] = '\0';
        
        records[i].address[0] = '1';
        records[i].address[1] = '2';
        records[i].address[2] = '3';
        records[i].address[3] = '4';
        records[i].address[4] = '5';
        records[i].address[5] = '6';
        records[i].address[6] = '7';
        records[i].address[7] = '8';
        records[i].address[8] = '9';
        records[i].address[9] = '\0';
        
        records[i].phone[0] = '1';
        records[i].phone[1] = '2';
        records[i].phone[2] = '3';
        records[i].phone[3] = '4';
        records[i].phone[4] = '5';
        records[i].phone[5] = '6';
        records[i].phone[6] = '7';
        records[i].phone[7] = '8';
        records[i].phone[8] = '9';
        records[i].phone[9] = '\0';
    }
    
    for (i = 0; i < 10; i++) {
        printf("Name: %s\n", records[i].name);
        printf("Address: %s\n", records[i].address);
        printf("Phone: %s\n", records[i].phone);
    }
    
    return 0;
}