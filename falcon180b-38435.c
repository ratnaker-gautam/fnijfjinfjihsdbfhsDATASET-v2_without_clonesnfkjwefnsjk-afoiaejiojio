//Falcon-180B DATASET v1.0 Category: Firewall ; Style: systematic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define MAX_RULES 100

struct rule{
    char *ip;
    char *mask;
    int port;
    int action;
};

struct rule rules[MAX_RULES];
int num_rules = 0;

void add_rule(char *ip, char *mask, int port, int action){
    if(num_rules >= MAX_RULES){
        printf("Error: Maximum number of rules exceeded.\n");
        return;
    }

    rules[num_rules].ip = strdup(ip);
    rules[num_rules].mask = strdup(mask);
    rules[num_rules].port = port;
    rules[num_rules].action = action;

    num_rules++;
}

int match_rule(char *ip){
    int i;

    for(i = 0; i < num_rules; i++){
        if(match_ip(ip, rules[i].ip, rules[i].mask) && rules[i].port == -1){
            return rules[i].action;
        }
    }

    return 0;
}

int match_ip(char *ip1, char *ip2, char *mask){
    int i;
    int j;
    int k;
    int match = 1;

    for(i = 0, j = 0, k = 0; i < strlen(ip1) && j < strlen(ip2); i++){
        if(ip2[j] == '*'){
            while(k < strlen(mask) && mask[k]!= '*'){
                k++;
            }
            j++;
        }
        else if(ip2[j] == '?'){
            match = 0;
            break;
        }
        else if(ip1[i]!= ip2[j] && ip2[j]!= '*' && ip2[j]!= '?'){
            match = 0;
            break;
        }
        j++;
    }

    while(k < strlen(mask)){
        if(mask[k]!= '*'){
            match = 0;
            break;
        }
        k++;
    }

    return match;
}

int main(){
    add_rule("192.168.1.0", "255.255.255.0", 80, 1);
    add_rule("192.168.1.0", "255.255.255.0", 443, 1);
    add_rule("192.168.1.0", "255.255.255.0", -1, 0);

    char ip[16];

    while(1){
        printf("Enter IP address: ");
        scanf("%s", ip);

        int action = match_rule(ip);

        if(action == 1){
            printf("Allowed\n");
        }
        else{
            printf("Denied\n");
        }
    }

    return 0;
}