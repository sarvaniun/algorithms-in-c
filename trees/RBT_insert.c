#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    struct node* left;
    struct node* right;
    struct node* parent;
    int data;
    int color; //if 1 then red, if 0 then black.
} node;

node* create_node(int data, node** parent){
    node* newnode = (node*)malloc(sizeof(node));
    newnode->left = NULL;
    newnode->right = NULL;
    newnode->parent = *parent;
    newnode->data = data;
    newnode->color = 1; //red
    return newnode;
}

node* tree_insert(node** root, int data){
    node* cur = *root;
    node* parent = NULL;
    while(cur != NULL){
        if(data > cur->data){
            parent = cur;
            cur = cur->right;
        }
        else if(data < cur->data){
            parent = cur;
            cur = cur->left;
        }
    }
    node* newnode = create_node(data, &parent);
    if(parent == NULL){
        *root = newnode;
    }
    else if(newnode->data < parent->data){
        parent->left = newnode;
    }
    else{
        parent->right = newnode;
    }
    return newnode;
}

void left_rotate(node** root, node* x) {
    node* y = x->right;
    x->right = y->left;
    if (y->left != NULL) y->left->parent = x;
    
    y->parent = x->parent;
    if (x->parent == NULL) *root = y;
    else if (x == x->parent->left) x->parent->left = y;
    else x->parent->right = y;
    
    y->left = x;
    x->parent = y;
}

void right_rotate(node** root, node* y) {
    node* x = y->left;
    y->left = x->right;
    if (x->right != NULL) x->right->parent = y;
    
    x->parent = y->parent;
    if (y->parent == NULL) *root = x;
    else if (y == y->parent->left) y->parent->left = x;
    else y->parent->right = x;
    
    x->right = y;
    y->parent = x;
}

void rbt_insert(node** root, int data){
    node* x = tree_insert(root, data);
    node* p_x = NULL;
    node* p_p_x = NULL;
    node* y = NULL;
    //color is already set to red in the creation of the node.
    while(x != *root && (x->parent)->color == 1){
        p_x = x->parent;
        p_p_x = p_x->parent;
        if(p_p_x->left == p_x){
            //pp lies to the left of gp
            y = p_p_x->right; //then uncle lies to the right. 
            if(y != NULL && y->color == 1){
                p_x->color = 0;
                p_p_x->color = 1;
                y->color = 0;
                x = p_p_x;
            }
            else if(y == NULL || (y != NULL && y->color == 0)){
                if(p_x->right == x){
                    x = p_x;
                    left_rotate(root, x);
                }
                p_x->color = 0;
                p_p_x->color = 1;
                right_rotate(root, p_p_x);
            }
        }
        else{
            y = p_p_x->left; //then uncle lies to the right. 
            if(y != NULL && y->color == 1){
                p_x->color = 0;
                p_p_x->color = 1;
                y->color = 0;
                x = p_p_x;
            }
            else if(y == NULL || (y != NULL && y->color == 0)){
                if(p_x->left == x){
                    x = p_x;
                    right_rotate(root, x);
                }
                p_x->color = 0;
                p_p_x->color = 1;
                left_rotate(root, p_p_x);
            }
        }
    }
    (*root)->color = 0;
}

void inorder(node* root){
    if(root == NULL){
        return;
    }
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

node* create_rbt(int arr[], int n){
    node* root = NULL;
    for(int i = 0; i<n; i++){
        rbt_insert(&root, arr[i]);
    }
    printf("RBT created. Inorder traversal: ");    
    inorder(root);
    printf("\n");
    return root;
}

int main(){
    int arr[] = {4, 7, 12, 15, 3, 5, 14, 18, 16, 17};
    int n = 10;
    node* root = create_rbt(arr, n);
    return 0;
}