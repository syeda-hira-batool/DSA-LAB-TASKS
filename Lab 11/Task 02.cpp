#include <iostream>
using namespace std;

const int MAX = 101;

int oldGraph[MAX][MAX]; 
int newGraph[MAX][MAX];  
int n;
int cycle[MAX];
int cycleLength;
bool foundCycle;
int removeFrom, removeTo;

bool DFSUndirected(int u, int parent[], bool visited[]){
    visited[u] = true;

    for (int v = 1; v <= n; v++){
        if (oldGraph[u][v] == 1){
            if (!visited[v]){
                parent[v] = u;

                if (DFSUndirected(v, parent, visited)){
                	return true;
				}
            }
            else if (v != parent[u]){

                cycleLength = 0;

                int temp = u;

                while (temp != v){
                    cycle[cycleLength++] = temp;
                    temp = parent[temp];
                }

                cycle[cycleLength++] = v;

                cycle[cycleLength++] = u;

                removeFrom = u;
                removeTo = v;

                return true;
            }
        }
    }

    return false;
}


bool findOldCycle(){
    bool visited[MAX] = {false};
    int parent[MAX];

    for (int i = 1; i <= n; i++){
    	parent[i] = -1;
	}
    
    for (int i = 1; i <= n; i++){
        if (!visited[i]){
            if (DFSUndirected(i, parent, visited))
                return true;
        }
    }

    return false;
}


bool DFSDirected(int u, int state[], int parent[]){
    state[u] = 1;

    for (int v = 1; v <= n; v++){
        if (newGraph[u][v] == 1){
            if (state[v] == 0){
                parent[v] = u;

                if (DFSDirected(v, state, parent)){
                	return true;
				}
            }

            else if (state[v] == 1){

                int temp[MAX];
                int count = 0;

                int current = u;
                
                while (current != v){
                    temp[count++] = current;
                    current = parent[current];
                }

                temp[count++] = v;

                cycleLength = 0;

                for (int i = count - 1; i >= 0; i--){
                    cycle[cycleLength++] = temp[i];
                }

                cycle[cycleLength++] = v;

                removeFrom = u;
                removeTo = v;

                return true;
            }
        }
    }

    state[u] = 2;

    return false;
}


bool findNewCycle(){
	
    int state[MAX] = {0};
    int parent[MAX];

    for (int i = 1; i <= n; i++)
        parent[i] = -1;

    for (int i = 1; i <= n; i++){
        if (state[i] == 0){
            if (DFSDirected(i, state, parent))
                return true;
        }
    }

    return false;
}


void printCycle(){
    for (int i = 0; i < cycleLength; i++){
        cout << cycle[i];

        if (i != cycleLength - 1){
        	cout << " -> ";
		}
            
    }

    cout << endl;
}


int cleanOldNetwork(){
    int removed = 0;

    cout << "\n===== OLD NETWORK =====\n";

    while (findOldCycle()){
        cout << "\nCycle detected: ";
        printCycle();

        cout << "Suggested pipe to remove: "<< removeFrom << " - " << removeTo << endl;

        oldGraph[removeFrom][removeTo] = 0;
        oldGraph[removeTo][removeFrom] = 0;

        removed++;

        cout << "Pipe removed successfully!\n";
    }

    cout << "\nNo more cycles in old network.\n";

    return removed;
}


int cleanNewNetwork(){
    int removed = 0;

    cout << "\n===== NEW NETWORK =====\n";

    while (findNewCycle()){
        cout << "\nCycle detected: ";
        printCycle();

        cout << "Suggested pipe to remove: "
             << removeFrom << " -> " << removeTo << endl;

        newGraph[removeFrom][removeTo] = 0;

        removed++;

        cout << "Pipe removed successfully!\n";
    }

    cout << "\nNo more cycles in new network.\n";

    return removed;
}


int main(){
    int oldEdges, newEdges;

    cout << "===== WATER PIPELINE INSPECTOR =====\n";

    cout << "\nEnter number of junctions: ";
    cin >> n;

    if (n < 1 || n >= MAX){
        cout << "Invalid number of junctions!\n";
        return 0;
    }

    for (int i = 1; i <= n; i++){
        for (int j = 1; j <= n; j++){
            oldGraph[i][j] = 0;
            newGraph[i][j] = 0;
        }
    }

    cout << "\nEnter number of pipes in OLD network: ";
    cin >> oldEdges;

    cout << "\nEnter undirected pipes (u v):\n";

    for (int i = 0; i < oldEdges; i++){
        int u, v;
        cin >> u >> v;

        if (u < 1 || u > n || v < 1 || v > n){
            cout << "Invalid junction! Try again.\n";
            i--;
            continue;
        }

        oldGraph[u][v] = 1;
        oldGraph[v][u] = 1;
    }


    cout << "\nEnter number of pipes in NEW network: ";
    cin >> newEdges;

    cout << "\nEnter directed pipes (u v):\n";

    for (int i = 0; i < newEdges; i++){
        int u, v;
        cin >> u >> v;

        if (u < 1 || u > n || v < 1 || v > n){
            cout << "Invalid junction! Try again.\n";
            i--;
            continue;
        }

        newGraph[u][v] = 1;
    }


    int oldRemoved = cleanOldNetwork();

    int newRemoved = cleanNewNetwork();

    cout << "\n=================================\n";
    cout << "       FINAL INSPECTION REPORT\n";
    cout << "=================================\n";

    cout << "Old network pipes removed: "
         << oldRemoved << endl;

    cout << "New network pipes removed: "
         << newRemoved << endl;

    cout << "Total pipes removed: "
         << oldRemoved + newRemoved << endl;

    cout << "\nNetwork is safe\n";

    return 0;
}

