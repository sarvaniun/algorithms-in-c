#include <stdio.h>
#include <stdlib.h>
#define MAX 100

//no more than 100 vertices can be there

typedef struct{
    int* Queue;
    int front;
    int rear;
} Queue_t;

void init_queue(Queue_t* q){
    q->Queue = (int*)malloc(MAX*sizeof(int));
    q->front = -1;
    q->rear = -1;
}

void enqueue(Queue_t* q, int data){
    if((q->rear+1)%MAX == q->front){
        printf("Queue is full.\n");
        return;
    }
    
    if(q->front == -1){
        q->front = 0;
    }

    q->rear = (q->rear+1)%MAX;
    q->Queue[q->rear] = data;
    return;
}

int dequeue(Queue_t* q){
    int dequeued = -1;

    if(q->front == -1){
        printf("Queue is empty.\n");
        return dequeued;
    }

    if(q->front == q->rear){
        dequeued = q->Queue[q->front];
        q->front = q->rear = -1;
        return dequeued;
    }

    dequeued = q->Queue[q->front];
    q->front = ((q->front)+1)%MAX;
    return dequeued;
}

void init_in_degree_array(int n, int in_degree[], int graph[n][n]){
    for(int i = 0; i<n; i++){
        in_degree[i] = 0;
    }

    for(int i = 0; i<n; i++){
        for(int j = 0; j<n; j++){
            in_degree[i] = in_degree[i] + graph[j][i];
        }
    }
}

void remove_all_outgoing_edges_and_update_in_degree(int vertex, int n, int in_degree[], int graph[n][n], Queue_t* q){
    in_degree[vertex] = 999;
    for(int i = 0; i<n; i++){
        if(graph[vertex][i]){
            in_degree[i] = in_degree[i] - 1;
            if(in_degree[i] == 0){
                enqueue(q, i); //if neighbor becomes source, queue it
            }
            graph[vertex][i] = 0;
        }
    }
}

void topological_sort(int n, int graph[n][n]){
    int in_degree[n];
    init_in_degree_array(n, in_degree, graph);

    Queue_t* q = (Queue_t*)malloc(sizeof(Queue_t));
    init_queue(q);
    
    for(int i = 0; i<n; i++){
        if(in_degree[i] == 0){
            enqueue(q, i);
        }
    }

    int vertex = dequeue(q);
    remove_all_outgoing_edges_and_update_in_degree(vertex, n, in_degree, graph, q);
    printf("%c ", vertex+'A');

    while(q->front != -1){
        vertex = dequeue(q);
        remove_all_outgoing_edges_and_update_in_degree(vertex, n, in_degree, graph, q);
        printf("%c ",vertex+'A');
    } 
}

int main(){
    int n = 6;
    int graph[n][n];
    for(int i = 0; i<n; i++){
        for(int j = 0; j<n; j++){
            graph[i][j] = 0;
        }
    }
    graph[0][1] = 1; // A -> B
    graph[1][3] = 1; // B -> D
    graph[2][1] = 1; // C -> B
    graph[4][5] = 1; // E -> F
    //print_graph(graph, n);
    topological_sort(n, graph);
    printf("\n");
    return 0;
}