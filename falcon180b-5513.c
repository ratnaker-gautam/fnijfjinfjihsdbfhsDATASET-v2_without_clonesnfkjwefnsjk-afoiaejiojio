//Falcon-180B DATASET v1.0 Category: Building a JSON Parser ; Style: Cryptic
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

//Struct to hold JSON data
typedef struct json_data{
    char* key;
    char* val;
    struct json_data* next;
}json_data;

//Function to create a new JSON data node
json_data* create_node(char* key, char* val){
    json_data* new_node = (json_data*)malloc(sizeof(json_data));
    new_node->key = key;
    new_node->val = val;
    new_node->next = NULL;
    return new_node;
}

//Function to add a child node to a JSON data node
void add_child(json_data* parent, json_data* child){
    child->next = parent->next;
    parent->next = child;
}

//Function to print a JSON data node
void print_node(json_data* node){
    if(node == NULL)
        return;
    printf("Key: %s Value: %s\n", node->key, node->val);
    json_data* child = node->next;
    while(child!= NULL){
        print_node(child);
        child = child->next;
    }
}

//Function to parse a JSON string and return the root JSON data node
json_data* parse_json(char* json_str){
    char* token = strtok(json_str, " \t\r\n{}[],:");
    json_data* root = NULL;
    while(token!= NULL){
        if(isalpha(*token)){
            char* key_start = token;
            while(isalnum(*(token+1)) || *(token+1) == '_')
                token++;
            char* key = malloc(token - key_start + 2);
            strncpy(key, key_start, token - key_start);
            key[token - key_start] = 0;
            token++;
            if(*token!= ':')
                continue;
            token++;
            char* val_start = token;
            while(*(token+1)!= ',' && *(token+1)!= '}' && *(token+1)!= ']')
                token++;
            char* val = malloc(token - val_start + 2);
            strncpy(val, val_start, token - val_start);
            val[token - val_start] = 0;
            if(*token == '}' || *token == ']')
                token++;
            else
                token++;
            json_data* new_node = create_node(key, val);
            if(root == NULL)
                root = new_node;
            else{
                json_data* curr_node = root;
                while(curr_node->next!= NULL){
                    curr_node = curr_node->next;
                }
                curr_node->next = new_node;
            }
        }
        else if(*token == '{' || *token == '['){
            json_data* new_node = create_node(NULL, NULL);
            if(root == NULL)
                root = new_node;
            else{
                json_data* curr_node = root;
                while(curr_node->next!= NULL){
                    curr_node = curr_node->next;
                }
                curr_node->next = new_node;
            }
            token++;
            while(*token!= '}' && *token!= ']')
                token = strtok(NULL, " \t\r\n{}[],:");
            if(*token == '}' || *token == ']')
                token++;
        }
        else if(*token == '}' || *token == ']'){
            token++;
        }
    }
    return root;
}

int main(){
    char* json_str = "{\"name\":\"John\",\"age\":30,\"city\":\"New York\",\"hobbies\":[\"reading\",\"writing\",\"coding\"]}";
    json_data* root = parse_json(json_str);
    print_node(root);
    return 0;
}