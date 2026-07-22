#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int key;
    struct node* left;
    struct node* right;
} node;

node* create_node(int key){
    node* newnode = (node*)malloc(sizeof(node));
    newnode->key = key;
    newnode->left = NULL;
    newnode->right = NULL;
    return newnode;
}

void insert(node** root, int key){
    node* newnode = create_node(key);
    if(*root == NULL){
        *root = newnode;
        printf("Inserted key %d\n", key);
        return;
    }
    
    if(key < (*root)->key){
        insert(&(*root)->left, key);
    } else if(key > (*root)->key){
        insert(&(*root)->right, key);
    }
}

void search(node* root, int key){
    if(root == NULL){
        printf("Key %d not found!\n", key);
        return;
    }

    if(key == root->key){
        printf("Key %d found!\n", key);
    } else if(key < root->key){
        search(root->left, key);
    } else {
        search(root->right, key);
    }
}

int main(){
    node* root = NULL;
    int arr[] = {9,8,6,2,3,4,0};
    for(int i = 0; i < 7; i++){
        insert(&root, arr[i]);
    }

    for(int i = 0; i < 10; i++){
        search(root, i);
    }
    return 0;
}