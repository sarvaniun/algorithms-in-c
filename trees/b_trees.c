#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define t 3 //min-degree of btree
#define max_keys ((2*t) - 1)
#define min_keys (t - 1)

//a b-tree has either a min-degree t or an order m
//the minimum number of keys in a node is t-1 (obvio, the number of items is one less than number of branches)
//max branches = 2t, so max number of keys = 2t-1
//so, number of keys can only range from t-1 to 2t-1
//root is an exception to minimum number of keys, but not to the maximum number of keys

/*
Each node in a btree has:
1. number of keys in the node
2. a flag to indicate if the node is a leaf or not
3. keys in sorted order
4. child pointers
*/

//here, i'm assuming the keys are alphabets...

typedef struct node{
    int n; //number of keys
    bool is_leaf; //true if leaf, false if not leaf node
    char* array; //array of characters in sorted order
    struct node** child; //array of child pointers, dynamically allocated later on
} btree_node_t;

btree_node_t* create_empty_node(){
    btree_node_t* node = (btree_node_t*)malloc(sizeof(btree_node_t));
    node->n = 0; //since we created an empty node. 
    node->is_leaf = true; 
    node->array = (char*)malloc(max_keys * sizeof(char));
    node->child = (btree_node_t**)malloc((max_keys+1) * sizeof(btree_node_t*)); //maximum of 2t branches(child pointers) can be there. 
    for(int i = 0; i <= max_keys; i++){
        node->child[i] = NULL;
    }
    //no keys as of now in the node, we just allocated space for the keys, that's it.
    return node; 
}

void insert_key_into_btree(btree_node_t** root, char key){
    if(*root == NULL){
        btree_node_t* newnode = create_empty_node();
        newnode->array[0] = key;
        newnode->n++;
        *root = newnode;
        //no child pointers as of now. 
        printf("Inserted %d into btree.\n", key);
        return;    
    }

    //IMPORTANT: Insertion can only be done at leaf node :)

    btree_node_t* grandparent = NULL;
    btree_node_t* parent = NULL;
    btree_node_t* cur = *root;
    int child_ptr_idx = 0;  //default

    //2 pass procedure
    /*
    1. insert first. 
    2. check if max or not
    3. if max, make non max
    4. check for parent if max or not, continue same thing till non max. 
    */

    //to make non max: split. u should push the median element into the parent
    //median element is (n+1)/2 th element, i.e at (n+1)/2 - 1 index, i.e at index (n-1)/2

    if(cur->is_leaf){
        //you can insert here
        //insert at index = n, where n is the number of keys in this current node cur. 
        cur->array[cur->n] = key;
        //use insertion sort to insert key properly at appropriate position
        int j = cur->n-1; //last index of sorted region
        while(j >= 0 && cur->array[j] > key){
            cur->array[j+1] = cur->array[j]; //slide
            j--;
        }
        cur->array[j+1] = key; //insert
        cur->n++;

        //you've inserted now...you should now check if there's any problem, i.e if the node is full(max) or not
        while(cur->n == max_keys){
            //max node, make non max
            if(parent == NULL){
                //that means the root node itself is full
                //so you have to create a newnode and push the median element into that. 
                btree_node_t* newnode = create_empty_node();
                int split_idx = (cur->n + 1)/2 - 1;
                newnode->array[child_ptr_idx] = cur->array[split_idx];

                btree_node_t* newnode1 = create_empty_node();
                btree_node_t* newnode2 = create_empty_node();

                int i, j;
                for(i = 0, j = 0; i < split_idx && j < min_keys; i++, j++){
                    newnode1->array[j] = cur->array[i];
                }
                newnode1->n = min_keys;

                for(i = split_idx+1, j = 0; i < max_keys && j < min_keys; i++, j++){
                    newnode2->array[j] = cur->array[i];
                }
                newnode2->n = min_keys;

                newnode->is_leaf = false; //since you're branching now, you have children, you're not a leaf anymore.
                newnode->n++;
                newnode->child[child_ptr_idx] = newnode1;
                newnode->child[child_ptr_idx+1] = newnode2;
                *root = newnode;
                printf("Insertion done.\n");
                return;
            }

            //first shift all keys starting from child_ptr_idx+1 to n-1 in parent.
            for(int i = parent->n-1; i >= child_ptr_idx; i--){
                parent->array[i+1] = parent->array[i]; //basically making space in the parent for the cur's median elem to come and sit there. 
            }
            //push median up. 
            int split_idx = (cur->n + 1)/2 - 1;
            parent->array[child_ptr_idx] = cur->array[split_idx];
            parent->n++;
            //now, shift (child_ptr_idx+1)th index to index = n in parent->child pointers. 
            for(int i = parent->n; i >= child_ptr_idx+1; i--){
                parent->child[i+1] = parent->child[i];
            }
            //create newnode
            //in that, make newnode->n = min_keys
            //why? cause if u split a node with max keys = 2t-1, one key gone, so u hv 2t-2, and if u half that => t-1. 
            //then, copy cur->array[0..split_idx-1] to this newnode->array[0..t-2] (Since t-1 elements)
            //then create one more newnode
            //in that also, make newnode->n = min_keys
            //then copy cur->array[split_idx+1 to cur->n-1] to this newnode->array[0..t-2]
            //then do parent->child[i] =  first newnode u created
            //parent->child[i+1] = second newnode u created
            btree_node_t* newnode1 = create_empty_node();
            btree_node_t* newnode2 = create_empty_node();

            int i, j;
            for(i = 0, j = 0; i < split_idx && j < min_keys; i++, j++){
                newnode1->array[j] = cur->array[i];
            }
            newnode1->n = min_keys;

            for(i = split_idx+1, j = 0; i < max_keys && j < min_keys; i++, j++){
                newnode2->array[j] = cur->array[i];
            }
            newnode2->n = min_keys;

            //copy child pointers;
            for(i = 0, j = 0; i <= split_idx && j < t; i++, j++){
                newnode1->child[j] = cur->child[i];
            }

            for(i = split_idx+1, j = 0; i <= cur->n && j < t; i++, j++){
                newnode2->child[j] = cur->child[i];
            }

            parent->is_leaf = false;
            parent->child[child_ptr_idx] = newnode1;
            parent->child[child_ptr_idx+1] = newnode2;
            cur = parent;
            parent = grandparent;
        }
        printf("Inserted %c into btree.\n",key);
        return;
    }

    if(key < cur->array[0]){
        child_ptr_idx = 0;
        grandparent = parent;
        parent = cur;
        insert_key_into_btree(&cur->child[0], cur, key);
    } else if(key > cur->array[cur->n - 1]){
        child_ptr_idx = cur->n;
        grandparent = parent;
        parent = cur;
        insert_key_into_btree(&cur->child[cur->n], cur, key);
    } else {
        for(int i = 1; i <= cur->n-1; i++){
            if(key < cur->array[i] && key > cur->array[i-1]){
                child_ptr_idx = i;
                grandparent = parent;
                parent = cur;
                insert_key_into_btree(&cur->child[i], cur, key);
            }
        }
    }
}

int main(){
    btree_node_t* root = NULL;
    btree_node_t* parent = NULL;
    insert_key_into_btree(&root, parent,'C');
    insert_key_into_btree(&root, parent,'B');
    return 0;
}