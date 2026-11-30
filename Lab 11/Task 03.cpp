#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

string steps[MAX];
int duration[MAX];
int adj[MAX][MAX];
int indegree[MAX];

int EST[MAX];
int EFT[MAX];
int parent[MAX];

int n;

int findStep(string name){
    for (int i = 0; i < n; i++)
    {
        if (steps[i] == name)
            return i;
    }

    return -1;
}

void productionPlan(){
    int queue[MAX];
    int front = 0;
    int rear = 0;

    int topo[MAX];
    int count = 0;

    for (int i = 0; i < n; i++){
        EST[i] = 0;
        EFT[i] = 0;
        parent[i] = -1;
    }

    for (int i = 0; i < n; i++){
        if (indegree[i] == 0){
            queue[rear++] = i;
        }
    }

    while (front < rear){
        int u = queue[front++];

        topo[count++] = u;

        EFT[u] = EST[u] + duration[u];

        for (int v = 0; v < n; v++){
            if (adj[u][v] == 1){
                if (EFT[u] > EST[v]){
                    EST[v] = EFT[u];
                    parent[v] = u;
                }

                indegree[v]--;

                if (indegree[v] == 0){
                    queue[rear++] = v;
                }
            }
        }
    }

    if (count != n){
        cout << "\nInvalid production plan\n";
        return;
    }

    cout << "\nTopological Order:\n";

    for (int i = 0; i < count; i++){
        cout << steps[topo[i]] << " ";

    }

    cout << endl;

    int totalTime = 0;
    int lastStep = -1;

    for (int i = 0; i < n; i++){
        if (EFT[i] > totalTime){
            totalTime = EFT[i];
            lastStep = i;
        }
    }

    cout << "\nProduction Schedule:\n";

    cout << "Step\t\tDuration\tEST\tEFT\n";

    for (int i = 0; i < count; i++){
        int u = topo[i];

        cout << steps[u] << "\t\t"
             << duration[u] << "\t\t"
             << EST[u] << "\t"
             << EFT[u] << endl;
    }

    cout << "\nMinimum Hours Required: "
         << totalTime << " hours\n";

    int path[MAX];
    int pathSize = 0;

    int current = lastStep;

    while (current != -1){
        path[pathSize++] = current;
        current = parent[current];
    }
    
    cout << "\nCritical Path:\n";

    for (int i = pathSize - 1; i >= 0; i--){
        cout << steps[path[i]];

        if (i != 0)
            cout << " -> ";
    }

    cout << endl;
}

int main(){
    cout << "Enter number of production steps: ";
    cin >> n;

    for (int i = 0; i < n; i++){
        cout << "\nEnter step name: ";
        cin >> steps[i];

        cout << "Enter duration: ";
        cin >> duration[i];
    }

    int edges;

    cout << "\nEnter number of dependencies: ";
    cin >> edges;

    for (int i = 0; i < n; i++){
        indegree[i] = 0;

        for (int j = 0; j < n; j++)
        {
            adj[i][j] = 0;
        }
    }
    
    cout << "\nEnter dependencies (stepA stepB):\n";

    for (int i = 0; i < edges; i++){
        string a, b;

        cin >> a >> b;

        int u = findStep(a);
        int v = findStep(b);

        if (u == -1 || v == -1){
            cout << "Invalid step name!\n";
            return 0;
        }

        if (adj[u][v] == 0){
            adj[u][v] = 1;
            indegree[v]++;
        }
    }

    productionPlan();

    return 0;
}

