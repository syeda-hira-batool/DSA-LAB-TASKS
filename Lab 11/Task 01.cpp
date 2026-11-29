#include <iostream>
#include <string>
using namespace std;

const int MAX = 50;

string buildings[MAX];
int adj[MAX][MAX];

struct Node {
    int vertex;
    Node* next;
};

Node* adjList[MAX];
int vertices;
void checkConnectivity();
void DFS(int vertex, bool visited[]);

void initialize() {

    for (int i = 0; i < MAX; i++) {
        adjList[i] = NULL;

        for (int j = 0; j < MAX; j++) {
            adj[i][j] = 0;
        }
    }
}

int findBuilding(string name) {

    for (int i = 0; i < vertices; i++) {
        if (buildings[i] == name) {
            return i;
        }
    }

    return -1;
}

void clearLists() {

    for (int i = 0; i < vertices; i++) {

        Node* temp = adjList[i];

        while (temp != NULL) {
            Node* del = temp;
            temp = temp->next;
            delete del;
        }

        adjList[i] = NULL;
    }
}

void buildAdjList() {

    clearLists();

    for (int i = 0; i < vertices; i++) {

        for (int j = 0; j < vertices; j++) {

            if (adj[i][j] == 1) {

                Node* newNode = new Node;
                newNode->vertex = j;
                newNode->next = NULL;

                if (adjList[i] == NULL) {
                    adjList[i] = newNode;
                }
                else {
                    Node* temp = adjList[i];

                    while (temp->next != NULL) {
                        temp = temp->next;
                    }

                    temp->next = newNode;
                }
            }
        }
    }
}

void addWalkway() {

    string name1, name2;

    cout << "Enter first building: ";
    cin >> ws;
    getline(cin, name1);

    cout << "Enter second building: ";
    getline(cin, name2);

    int u = findBuilding(name1);
    int v = findBuilding(name2);

    if (u == -1 || v == -1) {
        cout << "Building not found!\n";
        return;
    }

    if (u == v) {
        cout << "Cannot connect a building to itself!\n";
        return;
    }

    if (adj[u][v] == 1) {
        cout << "Walkway already exists!\n";
        return;
    }

    adj[u][v] = 1;
    adj[v][u] = 1;

    buildAdjList();

    cout << "Walkway added successfully!\n";
}

void closeWalkway() {

    string name1, name2;

    cout << "Enter first building: ";
    cin >> ws;
    getline(cin, name1);

    cout << "Enter second building: ";
    getline(cin, name2);

    int u = findBuilding(name1);
    int v = findBuilding(name2);

    if (u == -1 || v == -1) {
        cout << "Building not found!\n";
        return;
    }

    if (u == v) {
        cout << "Cannot close a walkway to itself!\n";
        return;
    }

    if (adj[u][v] == 0) {
        cout << "No walkway exists between these buildings!\n";
        return;
    }

    adj[u][v] = 0;
    adj[v][u] = 0;

    buildAdjList();

    cout << "Walkway closed successfully!\n";

    checkConnectivity();
}

void showMap() {

    cout << "\n===== ADJACENCY MATRIX =====\n\n";

    cout << "\t";

    for (int i = 0; i < vertices; i++) {
        cout << buildings[i] << "\t";
    }

    cout << endl;

    for (int i = 0; i < vertices; i++) {

        cout << buildings[i] << "\t";

        for (int j = 0; j < vertices; j++) {
            cout << adj[i][j] << "\t";
        }

        cout << endl;
    }

    cout << "\n===== ADJACENCY LIST =====\n\n";

    for (int i = 0; i < vertices; i++) {

        cout << buildings[i] << " -> ";

        Node* temp = adjList[i];

        while (temp != NULL) {
            cout << buildings[temp->vertex] << " -> ";
            temp = temp->next;
        }

        cout << "NULL\n";
    }
}

void findRoute() {

    string sourceName, destinationName;

    cout << "Enter starting building: ";
    cin >> ws;
    getline(cin, sourceName);

    cout << "Enter destination building: ";
    getline(cin, destinationName);

    int source = findBuilding(sourceName);
    int destination = findBuilding(destinationName);

    if (source == -1 || destination == -1) {
        cout << "Building not found!\n";
        return;
    }

    bool visited[MAX] = { false };
    int parent[MAX];

    int queue[MAX];
    int front = 0, rear = -1;

    for (int i = 0; i < vertices; i++) {
        parent[i] = -1;
    }

    visited[source] = true;
    queue[++rear] = source;

    while (front <= rear) {

        int current = queue[front++];

        if (current == destination) {
            break;
        }

        Node* temp = adjList[current];

        while (temp != NULL) {

            int nextVertex = temp->vertex;

            if (!visited[nextVertex]) {

                visited[nextVertex] = true;
                parent[nextVertex] = current;

                queue[++rear] = nextVertex;
            }

            temp = temp->next;
        }
    }

    if (!visited[destination]) {
        cout << "No route available!\n";
        return;
    }

    int path[MAX];
    int count = 0;

    int current = destination;

    while (current != -1) {
        path[count++] = current;
        current = parent[current];
    }

    cout << "\nShortest Route:\n";

    for (int i = count - 1; i >= 0; i--) {

        cout << buildings[path[i]];

        if (i != 0) {
            cout << " -> ";
        }
    }

    cout << "\nTotal walkways: " << count - 1 << "\n";
}

void findNearbyBuildings() {

    bool visited[MAX] = { false };
    int level[MAX];

    int queue[MAX];
    int front = 0, rear = -1;

    for (int i = 0; i < vertices; i++) {
        level[i] = -1;
    }

    visited[0] = true;
    level[0] = 0;

    queue[++rear] = 0;

    while (front <= rear) {

        int current = queue[front++];

        Node* temp = adjList[current];

        while (temp != NULL) {

            int nextVertex = temp->vertex;

            if (!visited[nextVertex]) {

                visited[nextVertex] = true;

                level[nextVertex] = level[current] + 1;

                queue[++rear] = nextVertex;
            }

            temp = temp->next;
        }
    }

    cout << "\nBuildings exactly 1 walkway away:\n";

    for (int i = 0; i < vertices; i++) {
        if (level[i] == 1) {
            cout << buildings[i] << endl;
        }
    }

    cout << "\nBuildings exactly 2 walkways away:\n";

    for (int i = 0; i < vertices; i++) {
        if (level[i] == 2) {
            cout << buildings[i] << endl;
        }
    }

    cout << "\nBuildings exactly 3 walkways away:\n";

    for (int i = 0; i < vertices; i++) {
        if (level[i] == 3) {
            cout << buildings[i] << endl;
        }
    }
}

void DFS(int vertex, bool visited[]) {

    visited[vertex] = true;

    Node* temp = adjList[vertex];

    while (temp != NULL) {

        int nextVertex = temp->vertex;

        if (!visited[nextVertex]) {
            DFS(nextVertex, visited);
        }

        temp = temp->next;
    }
}

void checkConnectivity() {

    bool visited[MAX] = { false };

    DFS(0, visited);

    cout << "\n===== CONNECTIVITY CHECK =====\n";

    bool disconnected = false;

    for (int i = 0; i < vertices; i++) {

        if (!visited[i]) {

            cout << "WARNING: " << buildings[i]
                 << " is unreachable from Main Gate!\n";

            disconnected = true;
        }
    }

    if (!disconnected) {
        cout << "All buildings are reachable from Main Gate.\n";
    }
}

int main() {

    initialize();

    cout << "===== SMART CAMPUS NAVIGATION =====\n";

    cout << "Enter number of buildings: ";
    cin >> vertices;

    if (vertices < 1 || vertices > MAX) {
        cout << "Invalid number of buildings!\n";
        return 0;
    }

    cout << "\nEnter building names:\n";

    for (int i = 0; i < vertices; i++) {

        cout << "Building " << i << ": ";
        cin >> ws;
        getline(cin, buildings[i]);
    }

    cout << "\nNOTE: First building is the Main Gate.\n";

    int edges;

    cout << "\nEnter number of initial walkways: ";
    cin >> edges;

    if (edges < 0 || edges > (vertices * (vertices - 1)) / 2) {
        cout << "Invalid number of walkways!\n";
        clearLists();
        return 0;
    }

    for (int i = 0; i < edges; i++) {

        string name1, name2;

        cout << "\nEnter first building: ";
        cin >> ws;
        getline(cin, name1);

        cout << "Enter second building: ";
        getline(cin, name2);

        int u = findBuilding(name1);
        int v = findBuilding(name2);

        if (u == -1 || v == -1 || u == v) {
            cout << "Invalid walkway! Try again.\n";
            i--;
            continue;
        }

        if (adj[u][v] == 1) {
            cout << "Walkway already exists! Try again.\n";
            i--;
            continue;
        }

        adj[u][v] = 1;
        adj[v][u] = 1;
    }

    buildAdjList();

    int choice;

    do {

        cout << "\n\n========== MAIN MENU ==========\n";
        cout << "1. Add Walkway\n";
        cout << "2. Close Walkway\n";
        cout << "3. Show Map\n";
        cout << "4. Find Shortest Route (BFS)\n";
        cout << "5. Buildings 1, 2 and 3 Walkways Away\n";
        cout << "6. Check Connectivity (DFS)\n";
        cout << "7. Exit\n";

        cout << "\nEnter choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addWalkway();
                break;

            case 2:
                closeWalkway();
                break;

            case 3:
                showMap();
                break;

            case 4:
                findRoute();
                break;

            case 5:
                findNearbyBuildings();
                break;

            case 6:
                checkConnectivity();
                break;

            case 7:
                cout << "Exiting Campus Navigation System...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 7);

    clearLists();

    return 0;
}

