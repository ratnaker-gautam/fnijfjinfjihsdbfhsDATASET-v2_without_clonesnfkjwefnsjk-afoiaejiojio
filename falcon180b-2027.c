//Falcon-180B DATASET v1.0 Category: Syntax parsing ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

//Define the structure for a node in the syntax tree
typedef struct node{
    int data;
    struct node *left;
    struct node *right;
} Node;

//Function to create a new node
Node *createNode(int data){
    Node *newNode = (Node *)malloc(sizeof(Node));
    newNode->data = data;
    newNode->left = NULL;
    newNode->right = NULL;
    return newNode;
}

//Function to add a new node as the left child of an existing node
void addLeftChild(Node *parent, Node *child){
    parent->left = child;
}

//Function to add a new node as the right child of an existing node
void addRightChild(Node *parent, Node *child){
    parent->right = child;
}

//Function to print the syntax tree
void printSyntaxTree(Node *root){
    if(root == NULL){
        printf("Empty Tree\n");
        return;
    }
    printf("Syntax Tree:\n");
    printSyntaxTreeHelper(root, 0);
}

//Helper function for printing the syntax tree
void printSyntaxTreeHelper(Node *node, int level){
    if(node == NULL){
        return;
    }
    printSyntaxTreeHelper(node->right, level+1);
    for(int i=0;i<level;i++){
        printf(" ");
    }
    printf("%d\n", node->data);
    printSyntaxTreeHelper(node->left, level+1);
}

//Function to evaluate a syntax tree
int evaluateTree(Node *root){
    if(root == NULL){
        return 0;
    }
    switch(root->data){
        case '+':
            return evaluateTree(root->left) + evaluateTree(root->right);
        case '-':
            return evaluateTree(root->left) - evaluateTree(root->right);
        case '*':
            return evaluateTree(root->left) * evaluateTree(root->right);
        case '/':
            return evaluateTree(root->left) / evaluateTree(root->right);
        default:
            return root->data;
    }
}

//Function to parse a string and return the root of the syntax tree
Node *parse(char *expression){
    Node *root = NULL;
    char *token = strtok(expression, " ");
    while(token!= NULL){
        int data = atoi(token);
        Node *newNode = createNode(data);
        if(root == NULL){
            root = newNode;
        }else{
            addRightChild(root, newNode);
        }
        token = strtok(NULL, " ");
    }
    return root;
}

//Main function
int main(){
    char expression[100];
    printf("Enter an expression: ");
    scanf("%s", expression);
    Node *root = parse(expression);
    printf("Syntax Tree:\n");
    printSyntaxTree(root);
    printf("Evaluation: %d\n", evaluateTree(root));
    return 0;
}