#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#define INF 10000

typedef struct vertex{
    char v; //the vertex alphabet
    int distance; //this is the shortest direct edge distance from the nearest vertex in the tree 
    struct vertex* predecessor;
    bool selected; //initially false
} vertex;

void init(int V, int mincost_spanning_tree[V][V]){
    for(int i = 0 ; i < V; i++){
        for(int j = 0; j < V; j++){
            mincost_spanning_tree[i][j] = 0;
        }
    }
}

vertex* create_vertex(char v){
    vertex* myvertex = (vertex*)malloc(sizeof(vertex));
    myvertex->v = v;
    myvertex->distance = INF;
    myvertex->predecessor = NULL;
    myvertex->selected = false; 
    return myvertex;
}

void create_vertices(vertex* my_vertices[], int V){
    for(int i = 0; i < V; i++){
        my_vertices[i] = create_vertex('A'+i);
    }
}

void prims(int V, int graph[V][V], int mincost_spanning_tree[V][V]){
    init(V, mincost_spanning_tree);

    vertex* my_vertices[V];
    create_vertices(my_vertices, V);

    //nothing in tree as of now(no vertex in tree as of now)
    //add 1st vertex in tree(make selected)
    int min_vertex_idx = 0;
    for(int x = 1; x <= V-1; x++){
        int my_vertex_idx = min_vertex_idx;
        my_vertices[my_vertex_idx]->selected = true;
        //printf("Current vertex is %c.\n", my_vertex_idx+'A');
        //for all it's neighbours, if:
        //distance > edge weight from this vertex to that neighbour,
        //then do distance <- edge weight and predecessor = this vertex
        vertex* cur = my_vertices[my_vertex_idx];
        for(int i = 0; i < V; i++){
            //this is to traverse the graph and find neighbours which are not in the tree
            if((graph[my_vertex_idx][i] !=0 && graph[my_vertex_idx][i] !=INF) && (!my_vertices[i]->selected)){
                vertex* neighbor = my_vertices[i];
                //printf("%c is a neighbor.\n", i+'A');
                if(neighbor->distance > graph[my_vertex_idx][i]){
                    neighbor->distance = graph[my_vertex_idx][i];
                    neighbor->predecessor = cur;
                }
            }
        }

        //now, select min distance vertex from set of non selected vertices
        //V-1-1+1 = V-1 
        int min_distance;
        for(int i = 0; i < V; i++){
            if(!my_vertices[i]->selected){
                min_distance = my_vertices[i]->distance;
                min_vertex_idx = i; //initally
                break;
            }
        }

        vertex* min_vertex = my_vertices[min_vertex_idx]; //initially min_vertex_idx is equal to the index of the first non selected vertex
        for(int i = 0; i < V; i++){
            vertex* cur = my_vertices[i];
            if((cur->distance < min_distance) && (!cur->selected)){
                min_vertex_idx = i;
                min_distance = cur->distance;
                min_vertex = cur;
            }
        }
        
        //you got min_vertex and min_distance
        //add min_vertex to mincost_spanning_tree
        //how? Say A->B,  A is your vertex right now, and B is the minvertex. 
        //So, in the graph, look for row A, column B, and make that entry equal to the min_distance.
        vertex* predecessor = min_vertex->predecessor;
        int predecessor_idx = predecessor->v - 'A';
        mincost_spanning_tree[predecessor_idx][min_vertex_idx] = min_distance;
        printf("%c --%d--> %c\n",(my_vertex_idx+'A'), min_distance, ('A'+min_vertex_idx));
        //then, make this min_vertex as selected
        //for this min_vertex, make this your current vertex for the next iteration, and for that, again repeat the same procedure
        //of checking neighbors, then choosing minimum. 
        //repeat and stop when no of edges = V
    }
    return;
}

int compare(int V, int actual[V][V], int expected[V][V]){
    for(int i = 0; i < V; i++){
        for(int j = 0; j < V; j++){
            if(actual[i][j] != expected[i][j]){
                return 0;
            }
        }
    }
    return 1;
}

int main(){
    int passed = 0;
    int failed = 0;

    // Test 1: single-vertex graph
    {
        int graph1[1][1] = {
            {0}
        };

        int expected1[1][1] = {
            {0}
        };

        int actual1[1][1];

        prims(1, graph1, actual1);

        if(compare(1, actual1, expected1))
            passed++;
        else
            failed++;
    }

    // Test 2: two-vertex graph
    {
        int graph2[2][2] = {
            {0, 7},
            {7, 0}
        };

        int expected2[2][2] = {
            {0, 7},
            {0, 0}
        };

        int actual2[2][2];

        prims(2, graph2, actual2);

        if(compare(2, actual2, expected2))
            passed++;
        else
            failed++;
    }

    // Test 3: all equal weights (tests tie handling)
    {
        int graph3[4][4] = {
            {0, 1, 1, 1},
            {1, 0, 1, 1},
            {1, 1, 0, 1},
            {1, 1, 1, 0}
        };

        int expected3[4][4] = {
            {0, 1, 1, 1},
            {0, 0, 0, 0},
            {0, 0, 0, 0},
            {0, 0, 0, 0}
        };

        int actual3[4][4];

        prims(4, graph3, actual3);

        if(compare(4, actual3, expected3))
            passed++;
        else
            failed++;
    }

    // Test 4: unique MST with updates to predecessor
    {
        int graph4[5][5] = {
            {0, 10, 5, INF, INF},
            {10, 0, 6, 15, INF},
            {5, 6, 0, 4, 20},
            {INF, 15, 4, 0, 2},
            {INF, INF, 20, 2, 0}
        };

        int expected4[5][5] = {
            {0, 0, 5, 0, 0},
            {0, 0, 0, 0, 0},
            {0, 6, 0, 4, 0},
            {0, 0, 0, 0, 2},
            {0, 0, 0, 0, 0}
        };

        int actual4[5][5];

        prims(5, graph4, actual4);

        if(compare(5, actual4, expected4))
            passed++;
        else
            failed++;
    }

    // Test 5: your original graph
    {
        int graph5[6][6] = {
            {0, 9, 22, INF, 11, 12},
            {9, 0, 16, INF, 14, 8},
            {22, 16, 0, 15, 18, INF},
            {INF, INF, 15, 0, 3, INF},
            {11, 14, 18, 3, 0, INF},
            {12, 8, INF, INF, INF, 0}
        };

        int expected5[6][6] = {
            {0, 9, 0, 0, 11, 0},
            {0, 0, 0, 0, 0, 8},
            {0, 0, 0, 0, 0, 0},
            {0, 0, 15, 0, 0, 0},
            {0, 0, 0, 3, 0, 0},
            {0, 0, 0, 0, 0, 0}
        };

        int actual5[6][6];

        prims(6, graph5, actual5);

        if(compare(6, actual5, expected5))
            passed++;
        else
            failed++;
    }

    printf("\n=====================================\n");
    printf("Tests Passed : %d\n", passed);
    printf("Tests Failed : %d\n", failed);
    printf("Total Tests  : %d\n", passed + failed);
    printf("=====================================\n");

    return 0;
}