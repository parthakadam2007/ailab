
#include <stdio.h>
#include <math.h>

#define N 6
#define INF 999999

// Names of locations
char *name[N] = {
    "S", "A", "B", "C", "D", "G"
};

// GPS coordinates
float x[N] = {0, 2, 2, 4, 5, 7};
float y[N] = {0, 2, -1, 2, -1, 1};

// Weighted adjacency matrix
int graph[N][N] = {0};

// A* arrays
float g[N], h[N], f[N];

int parent[N];
int open[N], closed[N];

// Euclidean distance heuristic
float heuristic(int node, int goal)
{
    float dx = x[node] - x[goal];
    float dy = y[node] - y[goal];

    return sqrt(dx * dx + dy * dy);
}

// Display OPEN and CLOSED lists
void displayLists()
{
    printf("\nOPEN LIST:\n");

    int empty = 1;

    for (int i = 0; i < N; i++)
    {
        if (open[i])
        {
            printf("%s(g=%.2f, h=%.2f, f=%.2f) ",
                   name[i], g[i], h[i], f[i]);

            empty = 0;
        }
    }

    if (empty)
        printf("EMPTY");

    printf("\nCLOSED LIST:\n");

    empty = 1;

    for (int i = 0; i < N; i++)
    {
        if (closed[i])
        {
            printf("%s ", name[i]);
            empty = 0;
        }
    }

    if (empty)
        printf("EMPTY");

    printf("\n");
}

// Find node with minimum f value in OPEN
int findMin()
{
    int minNode = -1;
    float minValue = INF;

    for (int i = 0; i < N; i++)
    {
        if (open[i] && f[i] < minValue)
        {
            minValue = f[i];
            minNode = i;
        }
    }

    return minNode;
}

// A* Search algorithm
void AStar(int start, int goal)
{
    // Initialize all arrays
    for (int i = 0; i < N; i++)
    {
        g[i] = INF;
        h[i] = heuristic(i, goal);
        f[i] = INF;

        parent[i] = -1;
        open[i] = 0;
        closed[i] = 0;
    }

    // Insert start node into OPEN
    g[start] = 0;
    f[start] = g[start] + h[start];

    open[start] = 1;

    int iteration = 1;

    printf("\n========== A* SEARCH ==========\n");

    while (1)
    {
        // Select minimum f node
        int current = findMin();

        // No path exists
        if (current == -1)
        {
            printf("\nNo path found!\n");
            return;
        }

        // Remove from OPEN and add to CLOSED
        open[current] = 0;
        closed[current] = 1;

        printf("\nIteration %d\n", iteration++);

        printf("Selected Node: %s\n", name[current]);

        // Check whether goal is reached
        if (current == goal)
        {
            printf("Goal Reached!\n");

            displayLists();
            break;
        }

        // Explore adjacent nodes
        for (int i = 0; i < N; i++)
        {
            if (graph[current][i] > 0)
            {
                float newG = g[current] + graph[current][i];

                // Found a better path
                if (newG < g[i])
                {
                    g[i] = newG;
                    f[i] = g[i] + h[i];

                    parent[i] = current;

                    // Reopen node if necessary
                    open[i] = 1;
                    closed[i] = 0;
                }
            }
        }

        // Display lists after every expansion
        displayLists();
    }

    // Reconstruct final path
    int path[N];
    int count = 0;

    int temp = goal;

    while (temp != -1)
    {
        path[count++] = temp;
        temp = parent[temp];
    }

    printf("\n========== FINAL RESULT ==========\n");

    printf("Ambulance Route:\n");

    for (int i = count - 1; i >= 0; i--)
    {
        printf("%s", name[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nMinimum Travel Time: %.2f minutes\n", g[goal]);
}

int main()
{
    int start = 0; // Ambulance Station S
    int goal = 5;  // Accident Site G

    // Create undirected weighted graph
    graph[0][1] = graph[1][0] = 3;
    graph[0][2] = graph[2][0] = 3;

    graph[1][3] = graph[3][1] = 3;

    graph[2][4] = graph[4][2] = 3;

    graph[3][4] = graph[4][3] = 4;

    graph[3][5] = graph[5][3] = 4;

    graph[4][5] = graph[5][4] = 3;

    AStar(start, goal);

    return 0;
}
