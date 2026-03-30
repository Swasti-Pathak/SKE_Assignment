#include <stdio.h>

#define MAX_VERTICES 20

typedef struct {
    int vertices;
    int matrix[MAX_VERTICES][MAX_VERTICES];
} Graph;

void graph_init(Graph *graph, int vertices) {
    int i;
    int j;
    graph->vertices = vertices;
    for (i = 0; i < vertices; ++i) {
        for (j = 0; j < vertices; ++j)
            graph->matrix[i][j] = 0;
    }
}

// graph using adjacency matrix
void graph_build(Graph *graph) {
    int vertices;
    int edges;
    int is_undirected;
    int i;
    printf("vertices: ");
    scanf("%d", &vertices);
    if (vertices <= 0 || vertices > MAX_VERTICES) return;
    graph_init(graph, vertices);
    printf("edges: ");
    scanf("%d", &edges);
    printf("undirected (1 yes, 0 no): ");
    scanf("%d", &is_undirected);

    for (i = 0; i < edges; ++i) {
        int source;
        int destination;
        scanf("%d%d", &source, &destination);
        if (source >= 0 && source < vertices && destination >= 0 && destination < vertices) {
            graph->matrix[source][destination] = 1;
            if (is_undirected) graph->matrix[destination][source] = 1;
        }
    }
}

void graph_display(const Graph *graph) {
    int i;
    int j;
    if (graph->vertices <= 0) {
        printf("Graph is empty\n");
        return;
    }
    for (i = 0; i < graph->vertices; ++i) {
        for (j = 0; j < graph->vertices; ++j)
            printf("%d ", graph->matrix[i][j]);
        printf("\n");
    }
}

void dfs_visit(const Graph *graph, int vertex, int visited[]) {
    int i;
    visited[vertex] = 1;
    printf("%d ", vertex);
    for (i = 0; i < graph->vertices; ++i) {
        if (graph->matrix[vertex][i] && !visited[i]) dfs_visit(graph, i, visited);
    }
}

// depth first search
void dfs(const Graph *graph, int start) {
    int visited[MAX_VERTICES] = {0};
    if (start < 0 || start >= graph->vertices) return;
    dfs_visit(graph, start, visited);
    printf("\n");
}

// breadth first search
void bfs(const Graph *graph, int start) {
    int visited[MAX_VERTICES] = {0};
    int queue[MAX_VERTICES];
    int front = 0;
    int rear = 0;
    int i;
    if (start < 0 || start >= graph->vertices) return;
    visited[start] = 1;
    queue[rear++] = start;
    while (front < rear) {
        int vertex = queue[front++];
        printf("%d ", vertex);
        for (i = 0; i < graph->vertices; ++i) {
            if (graph->matrix[vertex][i] && !visited[i]) {
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
    printf("\n");
}

int main(void) {
    Graph graph;
    int choice = -1;
    graph.vertices = 0;
    while (choice != 0) {
        int start;
        printf("\n1.BuildAdjacencyMatrix 2.DisplayMatrix 3.DFS 4.BFS 0.Exit\nChoose: ");
        if (scanf("%d", &choice) != 1) return 0;
        if (choice == 1) graph_build(&graph);
        else if (choice == 2) graph_display(&graph);
        else if (choice == 3) {
            printf("start: ");
            scanf("%d", &start);
            dfs(&graph, start);
        } else if (choice == 4) {
            printf("start: ");
            scanf("%d", &start);
            bfs(&graph, start);
        }
    }
    return 0;
}

/*
Sample Output:
1.BuildAdjacencyMatrix 2.DisplayMatrix 3.DFS 4.BFS 0.Exit
Choose: 1
vertices: 4
edges: 4
undirected (1 yes, 0 no): 1
0 1
0 2
1 3
2 3

1.BuildAdjacencyMatrix 2.DisplayMatrix 3.DFS 4.BFS 0.Exit
Choose: 2
0 1 1 0
1 0 0 1
1 0 0 1
0 1 1 0

1.BuildAdjacencyMatrix 2.DisplayMatrix 3.DFS 4.BFS 0.Exit
Choose: 3
start: 0
0 1 3 2

1.BuildAdjacencyMatrix 2.DisplayMatrix 3.DFS 4.BFS 0.Exit
Choose: 4
start: 0
0 1 2 3
*/
