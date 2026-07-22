#include <stdio.h>
#include <stdlib.h>

void init_in_degree_array(int n, int in_degree[n], int graph[n][n]){
    for(int i = 0; i<n; i++){
        in_degree[i] = 0;
    }

    for(int i = 0; i<n; i++){ //for fixing the column number in the graph adj matrix
        for(int j = 0; j<n; j++){ //for iterating over the column from top to bottom 
            in_degree[i] = in_degree[i] + graph[j][i];
        }
    }
}

#define IS_EDGE_PRESENT(graph, start, end) ((graph)[start][end])

void remove_all_outgoing_edges_and_update_in_degree(int vertex, int n, int graph[n][n], int in_degree[n]){
    in_degree[vertex] = 999;
    for(int i = 0; i<n; i++){
        if(IS_EDGE_PRESENT(graph, vertex, i)){ //if outgoing link from vertex to i, like vertex->i
            in_degree[i] = in_degree[i]-1; //i is neighbor, so decrement its in_degree
            graph[vertex][i] = 0; //make it 0
        }
    }
}

void print_array(int array[], int n){
    for(int i = 0; i<n; i++){
        printf("%d ", array[i]);
    }
    printf("\n");
}

int graph_not_deleted(int in_degree[], int n){
    for(int i = 0; i<n; i++){
        if(in_degree[i] != 999){ //if atleast one value u find that has some other value than 999, that means all vertices arent deleted yet
            return 1;//so return true, that graph isnt deleted.
        }
    }
    return 0; //if u find that all values are 999, then graph is deleted, so return 0 (false)
}

void topological_sort(int n, int graph[n][n]){
    int in_degree[n];
    init_in_degree_array(n, in_degree, graph);
    printf("in degree array: ");
    print_array(in_degree, n);

    int source_vertex;

    for(int i = 0; i<n; i++){
        if(in_degree[i] == 0){
            source_vertex = i;
            printf("%c ",source_vertex+'A');
            i = 0; //re-init i to zero so as to start from the very beginning
        }
        remove_all_outgoing_edges_and_update_in_degree(source_vertex, n, graph, in_degree);
    }
}

//void print_graph() {
    /*
A <- []
B <- [A, C]
D <- [B]
    */
//}

//#define NODE_LABEL(i) ('A' + (i))
//#define INVALID_IN_DEGREE_COUNT 999
//#define IS_INVALID(count) ((count) == INVALID_IN_DEGREE_COUNT)
//#define SET_INVALID(x) (x = INVALID_IN_DEGREE_COUNT)

//void print_in_degrees(int *in_degree, int n) {
    /*
    A: 0
    B: 2
    C: 0
    D: 1
    E: 0
    F: 1
    */
//    int i;
//    int count;
//    int first_zero = 1;

//    for(i = 0; i < n; i++) {
//        count = in_degree[i];
//        if (IS_INVALID(count)) {
//            continue;
//        }
//        if (count == 0 && first_zero) {
//            printf("  %c: %d (candidate)\n", NODE_LABEL(i), count);
//        } else {
//            printf("  %c: %d\n", NODE_LABEL(i), count);
//        }
//    }
//}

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