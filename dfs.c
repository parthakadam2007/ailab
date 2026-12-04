
#include <stdio.h>

#define MAX 10

char *locations[MAX] = {
    "Pharmacy",
    "Reception",
    "Corridor A",
    "Corridor B",
    "Lift",
    "Ward A",
    "Ward B",
    "Patient Room"
};

int graph[MAX][MAX] = {
    // 0  1  2  3  4  5  6  7
    { 0, 1, 1, 0, 0, 0, 0, 0 }, // Pharmacy
    { 1, 0, 0, 1, 0, 0, 0, 0 }, // Reception
    { 1, 0, 0, 1, 1, 0, 0, 0 }, // Corridor A
    { 0, 1, 1, 0, 0, 1, 0, 0 }, // Corridor B
    { 0, 0, 1, 0, 0, 0, 1, 0 }, // Lift
    { 0, 0, 0, 1, 0, 0, 1, 1 }, // Ward A
    { 0, 0, 0, 0, 1, 1, 0, 1 }, // Ward B
    { 0, 0, 0, 0, 0, 1, 1, 0 }  // Patient Room
};

// BFS function
void BFS(int start, int end)
{
    int visited[MAX] = {0};
    int parent[MAX];
    int queue[MAX];

    int front = 0, rear = 0;
    int count = 0;

    for (int i = 0; i < MAX; i++)
        parent[i] = -1;

    queue[rear++] = start;
    visited[start] = 1;

    printf("\nBFS Visited Locations:\n");

    while (front < rear)
    {
        int current = queue[front++];

        printf("%s -> ", locations[current]);
        count++;

        if (current == end)
            break;

        for (int i = 0; i < MAX; i++)
        {
            if (graph[current][i] == 1 && !visited[i])
            {
                visited[i] = 1;
                parent[i] = current;
                queue[rear++] = i;
            }
        }
    }

    printf("END\n");

    if (!visited[end])
    {
        printf("No path found!\n");
        return;
    }

    // Reconstruct path
    int path[MAX], size = 0;

    int temp = end;

    while (temp != -1)
    {
        path[size++] = temp;
        temp = parent[temp];
    }

    printf("BFS Final Path:\n");

    for (int i = size - 1; i >= 0; i--)
    {
        printf("%s", locations[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nNodes Explored by BFS: %d\n", count);
}

// DFS function
int visitedDFS[MAX];
int parentDFS[MAX];
int dfsCount;

int DFSUtil(int current, int end)
{
    visitedDFS[current] = 1;
    dfsCount++;

    printf("%s -> ", locations[current]);

    if (current == end)
        return 1;

    for (int i = 0; i < MAX; i++)
    {
        if (graph[current][i] == 1 && !visitedDFS[i])
        {
            parentDFS[i] = current;

            if (DFSUtil(i, end))
                return 1;
        }
    }

    return 0;
}

void DFS(int start, int end)
{
    for (int i = 0; i < MAX; i++)
    {
        visitedDFS[i] = 0;
        parentDFS[i] = -1;
    }

    dfsCount = 0;

    printf("\nDFS Visited Locations:\n");

    int found = DFSUtil(start, end);

    printf("END\n");

    if (!found)
    {
        printf("No path found!\n");
        return;
    }

    // Reconstruct path
    int path[MAX], size = 0;
    int temp = end;

    while (temp != -1)
    {
        path[size++] = temp;
        temp = parentDFS[temp];
    }

    printf("DFS Final Path:\n");

    for (int i = size - 1; i >= 0; i--)
    {
        printf("%s", locations[path[i]]);

        if (i > 0)
            printf(" -> ");
    }

    printf("\nNodes Explored by DFS: %d\n", dfsCount);
}

int main()
{
    int choice;
    int start = 0; // Pharmacy
    int end = 7;   // Patient Room

    do
    {
        printf("\n===== HOSPITAL DELIVERY ROBOT =====\n");
        printf("1. Display Hospital Locations\n");
        printf("2. Find Route using BFS\n");
        printf("3. Find Route using DFS\n");
        printf("4. Compare BFS and DFS\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("\nHospital Locations:\n");

                for (int i = 0; i < MAX; i++)
                    printf("%d. %s\n", i, locations[i]);

                break;

            case 2:
                BFS(start, end);
                break;

            case 3:
                DFS(start, end);
                break;

            case 4:
                printf("\n===== BFS vs DFS COMPARISON =====\n");

                printf("\nRunning BFS:\n");
                BFS(start, end);

                printf("\nRunning DFS:\n");
                DFS(start, end);

                break;

            case 5:
                printf("\nExiting Program...\n");
                break;

            default:
                printf("\nInvalid Choice! Try Again.\n");
        }

    } while (choice != 5);

    return 0;
}
  