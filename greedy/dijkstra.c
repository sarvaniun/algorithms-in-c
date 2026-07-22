#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>
#include <assert.h>
#define INF 100000 
#define MAX_V 20
#define MAX_PATH 100

/*
In dijkstra, we are given a graph. Can be directed or undirected.
Each edge has a weight associated with it, which cannot be negative.
Source will be given
We have to find shortest path from source to every other destination(vertex)
And the distance also. 
*/

typedef struct vertex{
    char v;
    int d; //distance
    struct vertex* p; //predecessor
    bool selected; //if selected then 1, else 0.
} vertex;

static vertex* create_vertex(char v){
    vertex* myvertex = (vertex*)malloc(sizeof(vertex));
    myvertex->v = v;
    myvertex->d = INF;
    myvertex->p = NULL;
    myvertex->selected = false;
    return myvertex;
}

typedef struct node{
    char v;
    struct node* next;
} node;

static node* create_ll_node(char v){
    node* newnode = (node*)malloc(sizeof(node));
    newnode->v = v;
    newnode->next = NULL;
    return newnode;
}

static void add_to_ll(node** head, node* newnode){
    //insertion at front only.
    if(*head == NULL){
        *head = newnode;
        return;
    }

    newnode->next = *head;
    *head = newnode;
    return;
}

static node* build_path(char v, vertex my_vertices[]){
    node* head = NULL;
    //v is the destination
    //starting from destination, track predecessors till predecessor = NULL. 

    vertex* predecessor = NULL;
    do{
        node* newnode = create_ll_node(v);
        add_to_ll(&head, newnode);
        if(my_vertices[v-'A'].p != NULL){
            v = (my_vertices[v-'A'].p)->v; //the vertex we just dealt with's predecessor is now the new vertex we're gonna deal with
        }
        //find this new vertex's predecessor
        predecessor = my_vertices[v-'A'].p;
    } while(predecessor != NULL);

    return head;
}

typedef struct {
    int distances[MAX_V];
    char paths[MAX_V][MAX_PATH];
} Result;

Result dijkstra(char source_vertex, int V, int graph[V][V]){
    //V is the number of vertices in the graph
    vertex my_vertices[V];
    for(int i = 0; i < V; i++){
        //probably create an array of vertices... do we need an array of pointers here? idts. let's see.
        my_vertices[i] = *(create_vertex('A'+i));
        if(my_vertices[i].v == source_vertex){
            my_vertices[i].d = 0;
            my_vertices[i].p = NULL;
        }
    }

    //all vertices now created. 
    //source also, d = 0 done. 

    for(int i = 0; i < V; i++){
        //1. extract-min 2. relaxation
        //move the extracted min vertex from not selected to selected
        int vertex_min_idx;
        for(int j = 0; j < V; j++){
            if(!my_vertices[j].selected){
                vertex_min_idx = j;
            }
        }
        for(int j = 0; j < V; j++){
            if(!my_vertices[j].selected && my_vertices[j].d < my_vertices[vertex_min_idx].d){
                vertex_min_idx = j;
            }
        }
        //min vertex extraction done
        //hv to move
        my_vertices[vertex_min_idx].selected = true;
        //moved. 
        
        //now, find it's neighbours in not_selected
        int u = my_vertices[vertex_min_idx].v - 'A'; //row idx for our selected min vertex u 
        for(int v = 0; v < V; v++){
            //examine that row
            if(graph[u][v] != 0 && !my_vertices[v].selected){
                if(graph[u][v] < 0){
                    printf("Dijkstra's algorithm cannot work on negative edge weights.\n");
                    exit(1);
                }

                //edge from u(our min vertex) to v (neighbor vertex i) exists
                //i.e., edge u->v exists
                //relaxing edge
                if(my_vertices[v].d > (my_vertices[u].d + graph[u][v])){
                    my_vertices[v].d = my_vertices[u].d + graph[u][v];
                    my_vertices[v].p = &(my_vertices[u]);
                }
            }
        }
    }

    //At the end, all vertices moved to selected. 
    //Now, print distance, path for all. 
    Result r;
    for(int i = 0; i < V; i++){
        char path[MAX_PATH] = "";
        path[0] = source_vertex;
        path[1] = '-';
        if(my_vertices[i].v != source_vertex){
            r.distances[i] = my_vertices[i].d;
            char v = 'A' + i;
            char buffer[MAX_PATH];
            node* head = build_path(v, my_vertices);
            for(node* cur = head; cur; cur = cur->next){
                if(cur->next != NULL){
                    snprintf(buffer, MAX_PATH, "%c-", cur->v);
                    strcat(path, buffer);
                } else {
                    //this is the last node
                    snprintf(buffer, MAX_PATH, "%c", cur->v);
                    strcat(path, buffer);
                }
                strcpy(r.paths[i], path);
            }
            printf("NULL\n");
        }
    }
    return r;
}

int tests_passed = 0;
int tests_failed = 0;

void check_int(const char *test_name, int expected, int actual) {
    if (expected == actual) {
        printf("[PASS] %s\n", test_name);
        tests_passed++;
    } else {
        printf("[FAIL] %s\n", test_name);
        printf("       Expected: %d\n", expected);
        printf("       Actual  : %d\n", actual);
        tests_failed++;
    }
}

void check_string(const char *test_name, const char *expected, const char *actual) {
    if (strcmp(expected, actual) == 0) {
        printf("[PASS] %s\n", test_name);
        tests_passed++;
    } else {
        printf("[FAIL] %s\n", test_name);
        printf("       Expected: %s\n", expected);
        printf("       Actual  : %s\n", actual);
        tests_failed++;
    }
}

int main() {

    printf("\n========== TEST 1 ==========\n");

    // A --5--> B
    int graph1[2][2] = {
        {0,5},
        {0,0}
    };

    Result r1 = dijkstra('A', 2, graph1);

    check_int(
        "Distance A->B",
        5,
        r1.distances['B'-'A']
    );

    check_string(
        "Path A->B",
        "A-B",
        r1.paths['B'-'A']
    );


    printf("\n========== TEST 2 ==========\n");

    // A --10--> B
    // A --3-->  C
    // C --2-->  B

    int graph2[3][3] = {
        {0,10,3},
        {0,0,0},
        {0,2,0}
    };

    Result r2 = dijkstra('A', 3, graph2);

    check_int(
        "Distance A->B",
        5,
        r2.distances['B'-'A']
    );

    check_string(
        "Path A->B",
        "A-C-B",
        r2.paths['B'-'A']
    );

    check_int(
        "Distance A->C",
        3,
        r2.distances['C'-'A']
    );

    check_string(
        "Path A->C",
        "A-C",
        r2.paths['C'-'A']
    );


    printf("\n========== TEST 3 ==========\n");

    // A -> B -> C -> D

    int graph3[4][4] = {
        {0,1,0,0},
        {0,0,2,0},
        {0,0,0,3},
        {0,0,0,0}
    };

    Result r3 = dijkstra('A', 4, graph3);

    check_int(
        "Distance A->D",
        6,
        r3.distances['D'-'A']
    );

    check_string(
        "Path A->D",
        "A-B-C-D",
        r3.paths['D'-'A']
    );


    printf("\n========== TEST 4 ==========\n");

    // A --4--> B --1--> D
    // |
    // 1
    // |
    // v
    // C --2--> B
    // C --5--> D

    int graph4[4][4] = {
        {0,4,1,0},
        {0,0,0,1},
        {0,2,0,5},
        {0,0,0,0}
    };

    Result r4 = dijkstra('A', 4, graph4);

    check_int(
        "Distance A->D",
        4,
        r4.distances['D'-'A']
    );

    check_string(
        "Path A->D",
        "A-C-B-D",
        r4.paths['D'-'A']
    );


    printf("\n========== TEST 5 ==========\n");

    // A --2--> B
    //
    // C isolated

    int graph5[3][3] = {
        {0,2,0},
        {0,0,0},
        {0,0,0}
    };

    Result r5 = dijkstra('A', 3, graph5);

    check_int(
        "Distance A->B",
        2,
        r5.distances['B'-'A']
    );

    check_int(
        "Distance A->C",
        INF,
        r5.distances['C'-'A']
    );


    printf("\n=====================================\n");
    printf("Tests Passed : %d\n", tests_passed);
    printf("Tests Failed : %d\n", tests_failed);
    printf("Total Tests  : %d\n", tests_passed + tests_failed);
    printf("=====================================\n");

    return 0;
}