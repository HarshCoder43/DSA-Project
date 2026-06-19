#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <climits>

using namespace std;

/* DFS */
void DFS(int node, vector<vector<int>>& graph, vector<bool>& visited)
{
    visited[node] = true;
    cout << node << " ";

    for(int next : graph[node])
    {
        if(!visited[next])
            DFS(next, graph, visited);
    }
}

/* BFS */
void BFS(int start, vector<vector<int>>& graph)
{
    vector<bool> visited(graph.size(), false);
    queue<int> q;

    q.push(start);
    visited[start] = true;

    while(!q.empty())
    {
        int node = q.front();
        q.pop();

        cout << node << " ";

        for(int next : graph[node])
        {
            if(!visited[next])
            {
                visited[next] = true;
                q.push(next);
            }
        }
    }
}

/* Dijkstra */
void dijkstra(int source, vector<vector<pair<int,int>>>& graph)
{
    int n = graph.size();

    vector<int> dist(n, INT_MAX);

    priority_queue<
        pair<int,int>,
        vector<pair<int,int>>,
        greater<pair<int,int>>
    > pq;

    dist[source] = 0;
    pq.push({0, source});

    while(!pq.empty())
    {
        int node = pq.top().second;
        int d = pq.top().first;
        pq.pop();

        if(d > dist[node])
            continue;

        for(auto edge : graph[node])
        {
            int next = edge.first;
            int wt = edge.second;

            if(dist[node] + wt < dist[next])
            {
                dist[next] = dist[node] + wt;
                pq.push({dist[next], next});
            }
        }
    }

    cout << "\nShortest Distances:\n";

    for(int i=0;i<n;i++)
    {
        cout << "Planet " << i << " = ";

        if(dist[i] == INT_MAX)
            cout << "Not Reachable";
        else
            cout << dist[i];

        cout << endl;
    }
}

int main()
{
    cout << "===== Interplanetary Mission Logistics Planner =====\n";

    /* ---------------------------
       PRIORITY QUEUE
    --------------------------- */

    int missions;

    cout << "\nEnter Number of Missions: ";
    cin >> missions;

    priority_queue<pair<int,string>> pq;

    for(int i=0;i<missions;i++)
    {
        string name;
        int priority;

        cout << "\nMission Name: ";
        cin >> name;

        cout << "Priority: ";
        cin >> priority;

        pq.push({priority,name});
    }

    cout << "\nMission Execution Order:\n";

    while(!pq.empty())
    {
        cout << pq.top().second
             << " (Priority "
             << pq.top().first
             << ")\n";

        pq.pop();
    }

    /* ---------------------------
       DIJKSTRA
    --------------------------- */

    int planets, routes;

    cout << "\nEnter Number of Planets: ";
    cin >> planets;

    vector<vector<pair<int,int>>> weightedGraph(planets);

    cout << "Enter Number of Routes: ";
    cin >> routes;

    cout << "\nEnter Source Destination Cost:\n";

    for(int i=0;i<routes;i++)
    {
        int u,v,w;
        cin >> u >> v >> w;

        weightedGraph[u].push_back({v,w});
        weightedGraph[v].push_back({u,w});
    }

    int source;

    cout << "\nEnter Source Planet: ";
    cin >> source;

    dijkstra(source, weightedGraph);

    /* ---------------------------
       DFS + BFS
    --------------------------- */

    int nodes, edges;

    cout << "\nEnter Number of Nodes: ";
    cin >> nodes;

    vector<vector<int>> graph(nodes);

    cout << "Enter Number of Edges: ";
    cin >> edges;

    cout << "\nEnter Connections:\n";

    for(int i=0;i<edges;i++)
    {
        int u,v;
        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int startNode;

    cout << "\nEnter Start Node: ";
    cin >> startNode;

    vector<bool> visited(nodes,false);

    cout << "\nDFS Traversal: ";
    DFS(startNode, graph, visited);

    cout << "\nBFS Traversal: ";
    BFS(startNode, graph);

    /* ---------------------------
       BINARY SEARCH
    --------------------------- */

    int n;

    cout << "\n\nEnter Number of Spacecrafts: ";
    cin >> n;

    vector<string> spacecraft(n);

    cout << "\nEnter Spacecraft Names in Sorted Order:\n";

    for(int i=0;i<n;i++)
    {
        cin >> spacecraft[i];
    }

    string target;

    cout << "\nEnter Spacecraft To Search: ";
    cin >> target;

    if(binary_search(spacecraft.begin(),
                     spacecraft.end(),
                     target))
    {
        cout << "Spacecraft Found\n";
    }
    else
    {
        cout << "Spacecraft Not Found\n";
    }

    return 0;
}