#include <stdio.h>
#include <stdlib.h>

typedef struct node{
    int data;
    struct node* next;
} node;

static node* create_node(int data){
    node* newnode = (node*)malloc(sizeof(node));
    newnode->data =data;
    newnode->next = NULL;
    return newnode;
}

int n = 6;
//ill write an input function for this probably later.

//create linked list to store topological order
node* head = NULL;

void append_front(int data){
    node* newnode = create_node(data);
    if(head == NULL){
        head = newnode;
        return;
    }
    newnode->next = head;
    head = newnode;
}

int* visited;
int* instack;

void init_arrays(){
    visited = (int*)calloc(n, sizeof(int));
    instack = (int*)calloc(n, sizeof(int));
}

void dfs(int graph[n][n], int vertex){
    instack[vertex] = 1; //mark that the call for this vertex is open in stack by marking it 1
    for(int i = 0; i < n; i++){ 
        if(graph[vertex][i] == 1){ //if this vertex has a neighbor, then:
            if(visited[i] == 0){ //if not visited
                visited[i] = 1; //mark the neighbor as visited, and call dfs for it
                dfs(graph, i);
            }
            else{
                //if visited then:
                if(instack[i] == 1){ //check if the call is still open in stack, if so, graph contains cycle
                    //back edge encountered. 
                    printf("Graph contains cycle. \n");
                    exit(0);
                }
                //if call is not in stack and already visited, fine, ignore. dont do anything.
            }
        }
    }
    //no neighbors to explore
    //you're done with this call. 
    //add to topological order
    append_front(vertex); 
    instack[vertex] = 0; //call done, so pop from stack.
}

void DFS(int graph[n][n]){ //to restart dfs
    for(int i = 0; i<n; i++){
        if(visited[i] == 0){
            visited[i] = 1; //mark visited and call dfs
            dfs(graph, i);
        }
    }
}

void print_topological_ordering(int graph[n][n]){
    printf("Topological ordering: ");
    for(node* cur = head; cur; cur = cur->next){
        printf("%c ", cur->data+'A');
    }
    printf("\n");
}

int main(){
    int graph[n][n];
    init_arrays();
    for(int i = 0; i<n; i++){
        for(int j = 0; j<n; j++){
            graph[i][j] = 0;
        }
    }
    //graph is dag for valid topo order
    //graph[0][1] = 1;
    //graph[0][2] = 1;
    //graph[0][3] = 1;
    //graph[2][4] = 1;
    //graph[3][4] = 1; 
    //graph[0][1] = 1; // A -> B
    //graph[1][2] = 1; // B -> C
    //graph[2][3] = 1; // C -> D
    //graph[3][4] = 1; // D -> E
    //graph[4][1] = 1; // E -> B  (cycle)

    graph[0][1] = 1; // A -> B
    graph[1][3] = 1; // B -> D
    graph[2][1] = 1; // C -> B
    graph[4][5] = 1; // E -> F

    DFS(graph);
    print_topological_ordering(graph);
    return 0;
}