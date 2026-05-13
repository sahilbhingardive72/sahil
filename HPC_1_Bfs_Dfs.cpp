#include <iostream>
#include <vector>
#include <queue>
#include <list>
#include <omp.h>
#include <cstdlib>

using namespace std;

// 1. SEQUENTIAL BFS
void bfs(int start, int n, vector<list<int>> &adj){
    
    queue<int> q;
    vector<int> visited(n, 0);

    q.push(start);
    visited[start] = 1;

    while (!q.empty()){

        int front = q.front();
        q.pop();

        for (auto neighbour : adj[front]){

            if (!visited[neighbour]){

                visited[neighbour] = 1;
                q.push(neighbour);
            }
        }
    }
}

// 2. PARALLEL BFS
void bfs_parallel(int start, int n, vector<list<int>> &adj)
{
    queue<int> q;
    vector<int> visited(n, 0);

    q.push(start);
    visited[start] = 1;

    while (!q.empty()){

        int front = q.front();
        q.pop();

        vector<int> neighbours(adj[front].begin(), adj[front].end());

        #pragma omp parallel for
            for (int i = 0; i < neighbours.size(); i++){

                int neighbour = neighbours[i];

                #pragma omp critical 
                {
                    if (!visited[neighbour]){

                        visited[neighbour] = 1;
                        q.push(neighbour);
                    }
                }         
            }
    }
}

// Sequential DFS
void dfs(int start, int n, vector<list<int>> &adj, vector<int> &visited)
{
    visited[start] = 1;

    for (auto neighbour : adj[start])
    {
        if (!visited[neighbour])
        {
            dfs(neighbour, n, adj, visited);
        }
    }
}

// Parallel DFS
void dfs_parallel(int start, int n, vector<list<int>> &adj, vector<int> &visited)
{
    visited[start] = 1;

    vector<int> neighbours(adj[start].begin(), adj[start].end());

    #pragma omp parallel for
        for (int i = 0; i < neighbours.size(); i++)
        {
            int neighbour = neighbours[i];

            if (!visited[neighbour])
            {
                dfs_parallel(neighbour, n, adj, visited);
            }
        }
}

int main(){
    
    int n = 10000;
    int edges = 50000;

    vector<list<int>> adj(n);

    for (int i = 0; i < edges; i++)
    {
        int u = rand() % n;
        int v = rand() % n;

        if (u != v)
        {
            adj[u].push_back(v);
            adj[v].push_back(u);
        }
    }

    double start_time;
    double end_time;

    // 1. SEQUENTIAL BFS
    start_time = omp_get_wtime();
    bfs(0, n, adj);
    end_time = omp_get_wtime();

    cout << "Sequential BFS Time: "<< end_time - start_time << " seconds" << endl;

    // 2. PARALLEL BFS
    start_time = omp_get_wtime();
    bfs_parallel(0, n, adj);
    end_time = omp_get_wtime();

    cout << "Parallel BFS Time: "<< end_time - start_time << " seconds" << endl;

    //------------------------------------------------------------------------------

    // Sequential DFS timing
    vector<int> visited(n, 0);

    start_time = omp_get_wtime();
    dfs(0, n, adj, visited);
    end_time = omp_get_wtime();

    cout << "Sequential DFS Time: "<< end_time - start_time << " seconds" << endl;

    // Parallel DFS timing
    vector<int> visited2(n, 0);

    start_time = omp_get_wtime();
    dfs_parallel(0, n, adj, visited2);
    end_time = omp_get_wtime();

    cout << "Parallel DFS Time: "<< end_time - start_time << " seconds" << endl;

    return 0;
}

// Command to run code
// g++ -fopenmp filename.cpp -o filename
// ./filename