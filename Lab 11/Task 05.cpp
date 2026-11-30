#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;
const int MAXE = 10000;
const int INF = 1000000000;

string villages[MAX];

struct Edge{
    int u, v, cost;
};

Edge edges[MAXE];

int adj[MAX][MAX];
bool oldAdj[MAX][MAX];

int parent[MAX];

int n, m, oldCount;

int oldU[MAX];
int oldV[MAX];

int findVillage(string name){
    for (int i = 0; i < n; i++){
        if (villages[i] == name)
            return i;
    }

    return -1;
}


void initializeDSU(){
    for (int i = 0; i < n; i++){
        parent[i] = i;
    }
}

int findRoot(int x){
    if (parent[x] == x){
    	return x;
	}
	
    return parent[x] = findRoot(parent[x]);
}

bool unionSet(int a, int b){
    int rootA = findRoot(a);
    int rootB = findRoot(b);

    if (rootA == rootB){
    	return false;
	}
        

    parent[rootA] = rootB;

    return true;
}

void sortEdges(){
    for (int i = 0; i < m - 1; i++){
        for (int j = 0; j < m - i - 1; j++){
            if (edges[j].cost > edges[j + 1].cost){
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

int kruskal(){
    initializeDSU();

    int totalCost = 0;

    cout << "\n========== KRUSKAL'S ALGORITHM ==========\n";

    cout << "\nExisting links (FREE):\n";

    for (int i = 0; i < oldCount; i++){
        unionSet(oldU[i], oldV[i]);

        cout << villages[oldU[i]] << " - "
             << villages[oldV[i]] << " : 0 lakh\n";
    }

    sortEdges();

    cout << "\nNew links selected:\n";

    // STEP 3: Select cheapest edges without cycles
    for (int i = 0; i < m; i++){
        int u = edges[i].u;
        int v = edges[i].v;

        if (unionSet(u, v)){
            totalCost += edges[i].cost;

            cout << villages[u] << " - "
                 << villages[v] << " : "
                 << edges[i].cost << " lakh\n";
        }
    }

    cout << "\nKruskal Total Extra Cost: "
         << totalCost << " lakh\n";

    return totalCost;
}

int prim(){
    bool visited[MAX];

    int key[MAX];
    int par[MAX];

    int totalCost = 0;

    for (int i = 0; i < n; i++){
        visited[i] = false;
        key[i] = INF;
        par[i] = -1;
    }

    cout << "\n========== PRIM'S ALGORITHM ==========\n";

    for (int start = 0; start < n; start++){
        if (visited[start]){
        	continue;
		}

        key[start] = 0;

        while (true){
            int u = -1;
            int minCost = INF;

            for (int i = 0; i < n; i++){
                if (!visited[i] && key[i] < minCost){
                    minCost = key[i];
                    u = i;
                }
            }

            if (u == -1)
                break;

            visited[u] = true;

            if (par[u] != -1){
                totalCost += key[u];

                if (!oldAdj[par[u]][u]){
                    cout << villages[par[u]] << " - "
                         << villages[u] << " : "
                         << key[u] << " lakh\n";
                }
            }

            for (int v = 0; v < n; v++){
                if (!visited[v] &&
                    adj[u][v] != INF &&
                    adj[u][v] < key[v]){
                    key[v] = adj[u][v];
                    par[v] = u;
                }
            }
        }
    }

    cout << "\nPrim Total Extra Cost: "
         << totalCost << " lakh\n";

    return totalCost;
}


bool graphConnected(){
    initializeDSU();

    for (int i = 0; i < oldCount; i++){
        unionSet(oldU[i], oldV[i]);
    }

    for (int i = 0; i < m; i++){
        unionSet(edges[i].u, edges[i].v);
    }

    int root = findRoot(0);

    for (int i = 1; i < n; i++){
        if (findRoot(i) != root)
            return false;
    }

    return true;
}


void budgetPlan(int budget){
    bool visited[MAX];

    int key[MAX];
    int par[MAX];

    int totalCost = 0;
    int connected = 0;

    for (int i = 0; i < n; i++){
        visited[i] = false;
        key[i] = INF;
        par[i] = -1;
    }

    key[0] = 0;

    cout << "\n========== BUDGET PLAN ==========\n";

    while (true){
        int u = -1;
        int minCost = INF;

        for (int i = 0; i < n; i++){
            if (!visited[i] && key[i] < minCost){
                minCost = key[i];
                u = i;
            }
        }

        if (u == -1){
        	break;
		}

        if (totalCost + key[u] > budget){
        	break;
		}
		
        visited[u] = true;

        totalCost += key[u];
        connected++;

        for (int v = 0; v < n; v++){
            if (!visited[v] &&
                adj[u][v] != INF &&
                adj[u][v] < key[v]){
                key[v] = adj[u][v];
                par[v] = u;
            }
        }
    }

    cout << "\nVillages connected within budget:\n";

    for (int i = 0; i < n; i++){
        if (visited[i]){
        	cout << villages[i] << endl;
		}
            
    }

    cout << "\nNew links used:\n";

    for (int i = 0; i < n; i++){
        if (visited[i] && par[i] != -1){
            if (!oldAdj[par[i]][i]){
                cout << villages[par[i]] << " - "
                     << villages[i] << " : "
                     << key[i] << " lakh\n";
            }
        }
    }

    cout << "\nMaximum Villages Connected: "
         << connected << " / " << n << endl;

    cout << "Total Extra Cost: "
         << totalCost << " lakh\n";

    cout << "Remaining Budget: "
         << budget - totalCost << " lakh\n";
}


void findDisconnected(){
    initializeDSU();

    for (int i = 0; i < oldCount; i++){
        unionSet(oldU[i], oldV[i]);
    }

    for (int i = 0; i < m; i++){
        unionSet(edges[i].u, edges[i].v);
    }

    int root = findRoot(0);

    bool found = false;

    cout << "\n========== UNREACHABLE VILLAGES ==========\n";

    for (int i = 0; i < n; i++){
        if (findRoot(i) != root){
            cout << villages[i] << endl;
            found = true;
        }
    }

    if (!found){
        cout << "None. All villages are reachable from village 0.\n";
    }
}

int main(){
    cout << "Enter number of villages: ";
    cin >> n;

    if (n < 1 || n > MAX){
        cout << "Invalid number of villages!\n";
        return 0;
    }

    for (int i = 0; i < n; i++){
        cout << "Enter village " << i << ": ";
        cin >> villages[i];
    }

    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (i == j)
                adj[i][j] = 0;
            else
                adj[i][j] = INF;

            oldAdj[i][j] = false;
        }
    }

    cout << "\nEnter number of possible cable links: ";
    cin >> m;

    if (m < 0 || m > MAXE){
        cout << "Invalid number of links!\n";
        return 0;
    }

    cout << "\nEnter links (village1 village2 cost):\n";

    for (int i = 0; i < m; i++){
        string a, b;
        int cost;

        cin >> a >> b >> cost;

        int u = findVillage(a);
        int v = findVillage(b);

        if (u == -1 || v == -1 ||
            u == v || cost < 0){
            cout << "Invalid link!\n";
            return 0;
        }

        edges[i].u = u;
        edges[i].v = v;
        edges[i].cost = cost;

        if (cost < adj[u][v]){
            adj[u][v] = cost;
            adj[v][u] = cost;
        }
    }

    cout << "\nEnter number of old links: ";
    cin >> oldCount;

    if (oldCount < 0 || oldCount > MAX){
        cout << "Invalid number of old links!\n";
        return 0;
    }

    cout << "\nEnter old links (village1 village2):\n";

    for (int i = 0; i < oldCount; i++){
        string a, b;

        cin >> a >> b;

        int u = findVillage(a);
        int v = findVillage(b);

        if (u == -1 || v == -1 || u == v){
            cout << "Invalid old link!\n";
            return 0;
        }

        oldU[i] = u;
        oldV[i] = v;

        adj[u][v] = 0;
        adj[v][u] = 0;

        oldAdj[u][v] = true;
        oldAdj[v][u] = true;
    }

    int budget;

    cout << "\nEnter company budget (lakh): ";
    cin >> budget;

    if (budget < 0){
        cout << "Invalid budget!\n";
        return 0;
    }

    int kruskalCost = kruskal();

    int primCost = prim();

    cout << "\n========== MST COMPARISON ==========\n";

    cout << "Kruskal Total: "
         << kruskalCost << " lakh\n";

    cout << "Prim Total: "
         << primCost << " lakh\n";

    if (kruskalCost == primCost){
    	cout << "Both algorithms give the same total cost.\n";
	}
        
    else{
    	cout << "Error: MST costs do not match.\n";
	}
        

    bool connected = graphConnected();

    if (!connected || kruskalCost > budget){
        cout << "\nCannot connect all villages "
             << "within the available budget.\n";

        budgetPlan(budget);
    }
    else{
        cout << "\nBudget is sufficient to connect all villages.\n";
    }

    findDisconnected();

    return 0;
}

