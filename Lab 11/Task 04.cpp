#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;
const int INF = 1000000000;

string areas[MAX];
int adj[MAX][MAX];
int n;

int findArea(string name){
    for (int i = 0; i < n; i++)
    {
        if (areas[i] == name)
            return i;
    }

    return -1;
}

void dijkstra(int source, int dist[], int parent[]){
    bool visited[MAX];

    for (int i = 0; i < n; i++){
        dist[i] = INF;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[source] = 0;

    for (int count = 0; count < n; count++){
        int u = -1;
        int minDist = INF;

        for (int i = 0; i < n; i++){
            if (!visited[i] && dist[i] < minDist){
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = true;
        
        for (int v = 0; v < n; v++){
            if (adj[u][v] != INF && !visited[v]){
                if (dist[u] + adj[u][v] < dist[v]){
                    dist[v] = dist[u] + adj[u][v];
                    parent[v] = u;
                }
            }
        }
    }
}

void printPath(int source, int destination, int parent[]){
    int path[MAX];
    int size = 0;

    int current = destination;

    while (current != -1){
        path[size++] = current;

        if (current == source)
            break;

        current = parent[current];
    }

    if (path[size - 1] != source){
        cout << "No path exists";
        return;
    }

    for (int i = size - 1; i >= 0; i--){
        cout << areas[path[i]];

        if (i != 0)
            cout << " -> ";
    }
}

void deliveryRoute(int restaurant, int customer){
    int dist[MAX];
    int parent[MAX];

    dijkstra(restaurant, dist, parent);

    if (dist[customer] == INF){
        cout << "\nDelivery not possible to this area\n";
        return;
    }

    cout << "\nFastest Delivery Route:\n";

    printPath(restaurant, customer, parent);

    cout << "\nTravel Time: "
         << dist[customer] << " minutes\n";
}

void findBestRider(int riders[], int restaurant, int customer){
    int dist[MAX];
    int parent[MAX];

    int bestRider = -1;
    int minTime = INF;

    int bestParent[MAX];

    for (int i = 0; i < 3; i++){
        dijkstra(riders[i], dist, parent);

        if (dist[restaurant] < minTime){
            minTime = dist[restaurant];
            bestRider = i;

            for (int j = 0; j < n; j++){
                bestParent[j] = parent[j];
            }
        }
    }

    if (bestRider == -1 || minTime == INF){
        cout << "\nNo rider can reach the restaurant\n";
        return;
    }

    int dist2[MAX];
    int parent2[MAX];

    dijkstra(restaurant, dist2, parent2);

    if (dist2[customer] == INF){
        cout << "\nNo complete rider delivery is possible\n";
        return;
    }

    cout << "\nFastest Rider: "
         << areas[riders[bestRider]] << endl;

    cout << "Rider to Restaurant:\n";

    printPath(riders[bestRider], restaurant, bestParent);

    cout << "\nRider Travel Time: "
         << minTime << " minutes\n";

    cout << "\nRestaurant to Customer:\n";

    printPath(restaurant, customer, parent2);

    cout << "\nDelivery Travel Time: "
         << dist2[customer] << " minutes\n";

    cout << "\nTotal Trip Time: "
         << minTime + dist2[customer]
         << " minutes\n";
}

void rushHour(int restaurant, int customer){
    int a, b, choice;

    cout << "\nEnter first area index: ";
    cin >> a;

    cout << "Enter second area index: ";
    cin >> b;

    if (a < 0 || a >= n || b < 0 || b >= n || a == b){
        cout << "Invalid road!\n";
        return;
    }

    if (adj[a][b] == INF){
        cout << "No direct road exists between these areas!\n";
        return;
    }

    int oldTime = adj[a][b];

    cout << "\n1. Double road time";
    cout << "\n2. Block road";
    cout << "\nEnter choice: ";
    cin >> choice;

    if (choice == 1){
        adj[a][b] *= 2;
        adj[b][a] *= 2;
    }
    else if (choice == 2){
        adj[a][b] = INF;
        adj[b][a] = INF;
    }
    else{
        cout << "Invalid choice!\n";
        return;
    }

    int dist[MAX];
    int parent[MAX];

    dijkstra(restaurant, dist, parent);

    cout << "\nAfter Rush Hour:\n";

    if (dist[customer] == INF){
        cout << "Delivery not possible to this area\n";
        return;
    }

    cout << "New Fastest Route:\n";

    printPath(restaurant, customer, parent);

    cout << "\nNew Travel Time: "
         << dist[customer] << " minutes\n";

    int newTime = adj[a][b];

    adj[a][b] = oldTime;
    adj[b][a] = oldTime;

    int oldDist[MAX];
    int oldParent[MAX];

    dijkstra(restaurant, oldDist, oldParent);

    adj[a][b] = newTime;
    adj[b][a] = newTime;

    if (oldDist[customer] != INF){
        cout << "Minutes Added: "
             << dist[customer] - oldDist[customer]
             << " minutes\n";
    }
}

int main(){
    cout << "Enter number of city areas: ";
    cin >> n;

    for (int i = 0; i < n; i++){
        cout << "Enter area " << i << ": ";
        cin >> areas[i];
    }

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (i == j){
            	adj[i][j] = 0;
			}
            else{
            	adj[i][j] = INF;
			}
        }
    }

    int roads;

    cout << "\nEnter number of roads: ";
    cin >> roads;

    cout << "Enter road (area1 area2 travelTime):\n";

    for (int i = 0; i < roads; i++){
        string a, b;
        int time;

        cin >> a >> b >> time;

        int u = findArea(a);
        int v = findArea(b);

        if (u == -1 || v == -1 || time <= 0){
            cout << "Invalid road information!\n";
            return 0;
        }

        // Undirected weighted graph
        if (time < adj[u][v]){
            adj[u][v] = time;
            adj[v][u] = time;
        }
    }

    string restaurantName, customerName;

    cout << "\nEnter restaurant area: ";
    cin >> restaurantName;

    cout << "Enter customer area: ";
    cin >> customerName;

    int restaurant = findArea(restaurantName);
    int customer = findArea(customerName);

    if (restaurant == -1 || customer == -1){
        cout << "Invalid restaurant or customer area!\n";
        return 0;
    }

    deliveryRoute(restaurant, customer);

    int riders[3];

    cout << "\nEnter locations of 3 riders:\n";

    for (int i = 0; i < 3; i++){
        string name;
        cin >> name;

        riders[i] = findArea(name);

        if (riders[i] == -1){
            cout << "Invalid rider area!\n";
            return 0;
        }
    }

    findBestRider(riders, restaurant, customer);

    char choice;

    cout << "\nSimulate rush hour? (y/n): ";
    cin >> choice;

    if (choice == 'y' || choice == 'Y'){
        cout << "\nArea indexes:\n";

        for (int i = 0; i < n; i++){
            cout << i << " = " << areas[i] << endl;
        }

        rushHour(restaurant, customer);
    }

    return 0;
}

