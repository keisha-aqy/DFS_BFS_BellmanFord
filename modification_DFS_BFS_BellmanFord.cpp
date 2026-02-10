#include <iostream>
#include <list>
#include <climits>
#include <stdexcept>
#include <limits>
using namespace std;

namespace DFS {
    const int MAX_VERTICES = 100;
    list<int> adjList[MAX_VERTICES];
    bool visited[MAX_VERTICES];
    
    //reset visited
    //inisialisasi visited dengan false
    void resetVisited(int n) {
        for(int i = 0; i < n; i++) visited[i] = false;
    }

    //Add edge to graph
    void addEdge(int src, int dest) {
        adjList[src].push_back(dest);
    }

    //DFS Function
    void show_DFS(int vertex) {
        visited[vertex] = true;
        cout << vertex << " ";
        for(int adjVertex : adjList[vertex]) {
            if(!visited[adjVertex]) {
                show_DFS(adjVertex);
            }
        }
    }
}

namespace BFS {
    const int MAX_VERTICES = 100;
    list<int> adjList[MAX_VERTICES];
    bool visited[MAX_VERTICES];

    //Add edge to graph
    void addEdge(int src, int dest) {
        adjList[src].push_back(dest);
        adjList[dest].push_back(src);
    }

    //BFS Function
    void show_BFS(int startVertex, int numVertices) {

        //Set all unvisited node
        for(int i = 0; i < numVertices; i++) {
            visited[i] = false;
        }

        list<int> queue;

        visited[startVertex] = true;
        queue.push_back(startVertex);
        while(!queue.empty()) {
            int currVertex = queue.front();
            cout << "Visited " << currVertex << " ";
            queue.pop_front();

            for(int adjvertex : adjList[currVertex]) {
                if(!visited[adjvertex]) {
                    visited[adjvertex] = true;
                    queue.push_back(adjvertex);
                }
            }
        }
    }
}

namespace BellmanFord {
    const int MAX_EDGES = 100;
    const int MAX_VERTICES = 100;

    //Edge structure in regular array form
    int u[MAX_EDGES];   //Start vertex
    int v[MAX_EDGES];   //End vertex
    int w[MAX_EDGES];   //Weight

    //Print array distance
    void printDistance(int dist[], int V) {
        for(int i = 0; i < V; i++) {
            if(dist[i] == INT_MAX) {
                cout << "INF ";
            } else {
                cout << "Ke simpul " << i << " = " << dist[i] << " " << endl;
            }
        }
        cout << endl;
    }

    //Bellman-Ford function
    void BellmanFord(int V, int E, int source) {
        int dist[MAX_VERTICES];

        //inisialization distance to all vertex
        for(int i = 0; i < V; i++) {
            dist[i] = INT_MAX;
        }
        dist[source] = 0;

        //Relax all of the edge sebanyak V - 1 kali
        for(int i = 0; i < V - 1; i++) {
            for(int j = 0; j < E; j++) {
                if(dist[u[j]] != INT_MAX && dist[u[j]] + w[j] < dist[v[j]]) {
                    dist[v[j]] = dist[u[j]] + w[j];
                }
            }
        }

        // detection negative cycle
        for(int j = 0; j < E; j++) {
            if(dist[u[j]] != INT_MAX && dist[u[j]] + w[j] < dist[v[j]]) {
                cout << "Graph contains negative weight cycle" << endl;
                return;
            }
        }

        //print final result
        printDistance(dist, V);
    }
}

namespace menu {
    int menu_utama() {
        int men;
        cout << "======== GRAPH-based DATA SRTUCTURE AND ALGORITHM ========\n";
        cout << "1) Depth First Search (DFS)\n";
        cout << "2) Breadth First Search (BFS)\n";
        cout << "3) Bellaman Ford's\n";
        cout << "4) Close The program\n";
        cout << "===========================================================\n";
        

        //Exception handling
        try {
            //Input not a number (like alphabet)
            cout << "Choose the program : ";
            if(!(cin >> men)) {
                cin.clear();    //reset error flag
                cin.ignore(numeric_limits<streamsize>::max(), '\n');   //delete incorrect input
                 throw invalid_argument("Input must be a number.");
            }
            
            //Input invalid number
            if(men < 1 || men > 4) {
                throw out_of_range("Option only 1 to 4.");
            }

            return men;
        } catch (const invalid_argument& e) {
            cerr << "Error: " << e.what() << endl;
            return menu_utama();    //repeat input
        } catch (const out_of_range& e) {
            cerr << "Error: " << e.what() << endl;
            return menu_utama();    //repeat input
        }
    }

    int menu_DFS() {
        int dfs;
        cout << "-------- DFS --------\n";
        cout << "1) Add edge\n";
        cout << "2) Show DFS\n";
        cout << "3) Close the program\n";
        cout << "---------------------\n";

        //Exception handling
        try {
            //Input not a number (like alphabet)
            cout << "Choose the program : ";
            if(!(cin >> dfs)) {
                cin.clear();    //reset error flag
                cin.ignore(numeric_limits<streamsize>::max(), '\n');   //delete incorrect input
                 throw invalid_argument("Input must be a number.");
            }
            
            //Input invalid number
            if(dfs < 1 || dfs > 3) {
                throw out_of_range("Option only 1 to 3.");
            }

            return dfs;
        } catch (const invalid_argument& e) {
            cerr << "Error: " << e.what() << endl;
            return menu_utama();    //repeat input
        } catch (const out_of_range& e) {
            cerr << "Error: " << e.what() << endl;
            return menu_utama();    //repeat input
        }
    }

    int menu_BFS() {
        int bfs;
        cout << "\n-------- BFS --------\n";
        cout << "1) Add edge\n";
        cout << "2) Show BFS\n";
        cout << "3) Close the program\n";
        cout << "----------------------\n";

        try {
            //Input not a number (like alphabet)
            cout << "Choose the program : ";
            if(!(cin >> bfs)) {
                cin.clear();    //reset error flag
                cin.ignore(numeric_limits<streamsize>::max(), '\n');   //delete incorrect input
                 throw invalid_argument("Input must be a number.");
            }
            
            //Input invalid number
            if(bfs < 1 || bfs > 3) {
                throw out_of_range("Option only 1 to 3.");
            }

            return bfs;
        } catch (const invalid_argument& e) {
            cerr << "Error: " << e.what() << endl;
            return menu_utama();    //repeat input
        } catch (const out_of_range& e) {
            cerr << "Error: " << e.what() << endl;
            return menu_utama();    //repeat input
        }
    }
}

    void insert_DFS() {
        int src, dest;
        cout << "Enter source vertex : ";
        cin >> src;
        cout << "Enter destination vertex : ";
        cin >> dest;

        DFS::addEdge(src, dest);
    }

    void insert_BFS() {
        int src, dest;
        cout << "Enter source vertex : ";
        cin >> src;
        cout << "Enter destination vertex : ";
        cin >> dest;

        BFS::addEdge(src, dest);
    }


namespace BF = BellmanFord;

int main() {
    int choice;
    do {
        choice = menu::menu_utama();

        switch(choice) {
            case 1 : {
                int dfs_choice;
                do {
                    dfs_choice = menu::menu_DFS();
                    switch(dfs_choice) {
                        case 1 :
                            insert_DFS();
                            break;
                        case 2 :
                            int start;
                            cout << "Enter start vertex : ";
                            cin >> start;
                            DFS::resetVisited(DFS::MAX_VERTICES);
                            DFS::show_DFS(start);
                            cout << endl;
                        break;
                        case 3 :
                            cout << "Quit DFS\n";
                        break;
                    } 
                } while(dfs_choice != 3);
            break;
            }
            case 2 : {
                int bfs_choice;
                do {
                    bfs_choice = menu::menu_BFS();
                    switch(bfs_choice) {
                        case 1 :
                            insert_BFS();
                        break;
                        case 2 : {
                            int start, n;
                            cout << "Enter total number of vertices : ";
                            cin >> n;
                            cout << "Enter start vertex : ";
                            cin >> start;
                            BFS::show_BFS(start, n);
                            break;
                        }
                        case 3:
                            cout << "Quit BFS\n";
                        break;
                    }
                } while(bfs_choice != 3);
            break;
            }
            case 3 : {
                int V, E, source;
                cout << "Enter number of vertices : ";
                cin >> V;
                cout << "Enter number of edges : ";
                cin >> E;

                for(int i = 0; i < E; i++) {
                    cout << "Edge " << i + 1 << " - from, to, weight : ";
                    cin >> BF::u[i] >> BF::v[i] >> BF::w[i];
                }

                cout << "Enter source vertex : ";
                cin >> source;

                BF::BellmanFord(V, E, source);
                break;
            }
            break;
            case 4 :
                cout << "Thank you for using our program\n";
            break;
        }
    } while(choice != 4);

    return 0;
}


//untuk bellmand ford langsung masukkan jumlah verticesyang diinginkan dan langsung masukkan angka u, v, w yang diipisah pakai spasi
//untuk DFS gunakan push_back biar ngurutin simpul sesuai urutan (Kayak queue)