#include <iostream>
#include <fstream>
#include <queue>
#include <stack>
#include <string>
#include <sstream>
#include <cmath>
#include <climits>

using namespace std;

//-----------------------------------------
// STRUCT FOR SONG
//-----------------------------------------
struct Song {
    string title;
    string artist;
    string genre;
    string year;
    string popularity;
    int length;
    Song* next;
    Song* prev;
    Song* left;
    Song* right;
};

//-----------------------------------------
// GLOBAL DATA STRUCTURES
//-----------------------------------------
queue<Song*> songQueue;
stack<Song*> songStack;
Song* headSLL = NULL;
Song* headDLL = NULL;
Song* bstRoot = NULL;

#define MAX_HEAP_SIZE 500
Song* minHeap[MAX_HEAP_SIZE];
int heapSize = 0;

queue<Song*> playQueue;
stack<Song*> historyStack;

#define MAX_SONGS 500
Song* songArray[MAX_SONGS];
int songCount = 0;

const int HASH_TABLE_SIZE = 501;
Song* hashTable[HASH_TABLE_SIZE] = {NULL};
Song* hashChainingTable[HASH_TABLE_SIZE] = {NULL};

// Graph algorithms global variables
int parent[MAX_SONGS];

//-----------------------------------------
// BASIC UTILITIES
//-----------------------------------------
string toLowerCase(string str) {
    for (int i = 0; i < str.length(); i++)
        str[i] = tolower(str[i]);
    return str;
}

//-----------------------------------------
// HEAP FUNCTIONS (Min Heap by LENGTH)
//-----------------------------------------
void heapifyUp(int i) {
    while (i > 0 && minHeap[i]->length < minHeap[(i - 1) / 2]->length) {
        swap(minHeap[i], minHeap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

void heapifyDown(int i) {
    int smallest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    
    if (left < heapSize && minHeap[left]->length < minHeap[smallest]->length)
        smallest = left;
    if (right < heapSize && minHeap[right]->length < minHeap[smallest]->length)
        smallest = right;
    
    if (smallest != i) {
        swap(minHeap[i], minHeap[smallest]);
        heapifyDown(smallest);
    }
}

void insertToHeap(Song* song) {
    if (heapSize >= MAX_HEAP_SIZE) return;
    minHeap[heapSize] = song;
    heapifyUp(heapSize);
    heapSize++;
}

void showShortestSongsByLength() {
    cout << "\n=== Top 5 Shortest Songs ===\n";
    if (heapSize == 0) {
        cout << "No songs in heap!\n";
        return;
    }
    
    // Create a copy of the heap to display without destroying original
    Song* tempHeap[MAX_HEAP_SIZE];
    int tempSize = heapSize;
    for (int i = 0; i < heapSize; i++) {
        tempHeap[i] = minHeap[i];
    }
    
    int count = 0;
    while (tempSize > 0 && count < 5) {
        cout << (count + 1) << ". " << tempHeap[0]->title << " by " << tempHeap[0]->artist 
             << " (" << tempHeap[0]->length << " seconds)\n";
        
        // Remove min element
        tempHeap[0] = tempHeap[tempSize - 1];
        tempSize--;
        
        // Heapify down
        int i = 0;
        while (true) {
            int smallest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            
            if (left < tempSize && tempHeap[left]->length < tempHeap[smallest]->length)
                smallest = left;
            if (right < tempSize && tempHeap[right]->length < tempHeap[smallest]->length)
                smallest = right;
            
            if (smallest == i) break;
            
            swap(tempHeap[i], tempHeap[smallest]);
            i = smallest;
        }
        count++;
    }
}

//-----------------------------------------
// BST INSERT (by title)
//-----------------------------------------
Song* insertBST(Song* root, Song* song) {
    if (!root) return song;
    if (toLowerCase(song->title) < toLowerCase(root->title))
        root->left = insertBST(root->left, song);
    else
        root->right = insertBST(root->right, song);
    return root;
}

Song* searchBST(Song* root, string title) {
    if (!root) return NULL;
    if (toLowerCase(title) == toLowerCase(root->title)) return root;
    if (toLowerCase(title) < toLowerCase(root->title))
        return searchBST(root->left, title);
    return searchBST(root->right, title);
}

void searchSongByTitle() {
    string title;
    cout << "Enter title to search: ";
    cin.ignore();
    getline(cin, title);
    Song* found = searchBST(bstRoot, title);
    if (found)
        cout << "Found in BST: " << found->title << " by " << found->artist << endl;
    else
        cout << "Not found in BST.\n";
}

//-----------------------------------------
// READ FILE
//-----------------------------------------
void readFile(string filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Error opening file: " << filename << endl;
        cout << "Creating sample data for demonstration...\n";
        
        // Create diverse sample songs with different genres and lengths for testing
        string genres[] = {"Pop", "Rock", "Jazz", "Classical", "Electronic", "Hip-Hop", "Country", "Blues", "Reggae", "Folk"};
        string artists[] = {"Artist A", "Artist B", "Artist C", "Artist D", "Artist E", "Artist F", "Artist G", "Artist H", "Artist I", "Artist J"};
        
        for (int i = 1; i <= 10; i++) {
            Song* song = new Song;
            song->title = "Song " + to_string(i);
            song->artist = artists[i-1];
            song->genre = genres[i-1];
            song->year = "202" + to_string(i % 4);
            song->popularity = to_string(50 + i * 5);
            song->length = 120 + (i * 30) + (i % 3) * 20; // More varied lengths (120-350 seconds)
            song->next = NULL;
            song->prev = NULL;
            song->left = NULL;
            song->right = NULL;

            songQueue.push(song);
            songStack.push(song);
            playQueue.push(song);

            // SLL - Insert at beginning
            song->next = headSLL;
            headSLL = song;

            // DLL - Insert at beginning
            if (!headDLL) {
                headDLL = song;
            } else {
                song->next = headDLL;
                headDLL->prev = song;
                headDLL = song;
            }

            bstRoot = insertBST(bstRoot, song);
            insertToHeap(song);
            
            if (songCount < MAX_SONGS) {
                songArray[songCount++] = song;
            }
        }
        cout << "Sample songs created successfully.\n";
        return;
    }

    string line;
    getline(file, line); // skip header
    
    while (getline(file, line) && songCount < MAX_SONGS) {
        stringstream ss(line);
        string word;
        Song* song = new Song;
        song->next = NULL;
        song->prev = NULL;
        song->left = NULL;
        song->right = NULL;
        song->length = 0;

        getline(ss, song->title, ',');
        getline(ss, song->artist, ',');
        getline(ss, song->genre, ',');
        getline(ss, song->year, ',');

        // Skip some columns
        for (int i = 0; i < 6; ++i) getline(ss, word, ',');
        getline(ss, word, ',');
        stringstream lenConvert(word);
        lenConvert >> song->length;

        // Skip more columns
        for (int i = 0; i < 2; ++i) getline(ss, word, ',');
        getline(ss, song->popularity, '\n');

        songQueue.push(song);
        songStack.push(song);
        playQueue.push(song);

        // SLL - Insert at beginning
        song->next = headSLL;
        headSLL = song;

        // DLL - Insert at beginning
        if (!headDLL) {
            headDLL = song;
        } else {
            song->next = headDLL;
            headDLL->prev = song;
            headDLL = song;
        }

        bstRoot = insertBST(bstRoot, song);
        insertToHeap(song);
        songArray[songCount++] = song;
    }
    
    file.close();
    cout << "Songs loaded successfully. Total songs: " << songCount << "\n";
}

//-----------------------------------------
// Display SLL - FIXED
//-----------------------------------------
void printSinglyLinkedList() {
    cout << "\n=== All Songs (Singly Linked List) ===\n";
    if (!headSLL) {
        cout << "No songs available!\n";
        return;
    }
    
    Song* temp = headSLL;
    int count = 1;
    while (temp) {
        cout << count << ". " << temp->title << " by " << temp->artist 
             << " (" << temp->year << ") - " << temp->length << "s [" << temp->genre << "]\n";
        temp = temp->next;
        count++;
    }
    cout << "Total songs displayed: " << (count - 1) << "\n";
}

//-----------------------------------------
// Browse DLL - Interactive Navigation
//-----------------------------------------
void browseDoublyLinkedList() {
    cout << "\n=== Browse Songs (Doubly Linked List) ===\n";
    if (!headDLL) {
        cout << "No songs available!\n";
        return;
    }
    
    Song* current = headDLL;
    char choice;
    
    do {
        cout << "\n--- Current Song ---\n";
        cout << "Title: " << current->title << "\n";
        cout << "Artist: " << current->artist << "\n";
        cout << "Genre: " << current->genre << "\n";
        cout << "Year: " << current->year << "\n";
        cout << "Length: " << current->length << " seconds\n";
        cout << "Popularity: " << current->popularity << "\n";
        
        cout << "\nNavigation Options:\n";
        cout << "N - Next song\n";
        cout << "P - Previous song\n";
        cout << "Q - Quit browsing\n";
        cout << "Choice: ";
        cin >> choice;
        choice = toupper(choice);
        
        switch (choice) {
            case 'N':
                if (current->next) {
                    current = current->next;
                    cout << "Moving to next song...\n";
                } else {
                    cout << "You're at the last song!\n";
                }
                break;
            case 'P':
                if (current->prev) {
                    current = current->prev;
                    cout << "Moving to previous song...\n";
                } else {
                    cout << "You're at the first song!\n";
                }
                break;
            case 'Q':
                cout << "Exiting browse mode...\n";
                break;
            default:
                cout << "Invalid choice! Please enter N, P, or Q.\n";
        }
    } while (choice != 'Q');
}

//-----------------------------------------
// Play Next Song
//-----------------------------------------
void playNextSong() {
    if (!playQueue.empty()) {
        Song* song = playQueue.front();
        playQueue.pop();
        historyStack.push(song);
        cout << "♪ Now Playing: " << song->title << " by " << song->artist 
             << " (" << song->length << " seconds)\n";
    } else {
        cout << "No songs left in play queue.\n";
    }
}

//-----------------------------------------
// Show History
//-----------------------------------------
void showHistory() {
    if (historyStack.empty()) {
        cout << "No play history available.\n";
        return;
    }
    
    stack<Song*> temp = historyStack;
    cout << "\n=== Play History (Most Recent First) ===\n";
    int count = 1;
    while (!temp.empty()) {
        Song* s = temp.top();
        cout << count << ". " << s->title << " by " << s->artist << "\n";
        temp.pop();
        count++;
    }
}

//-----------------------------------------
// Linear Search
//-----------------------------------------
void linearSearchByTitle(string title) {
    for (int i = 0; i < songCount; i++) {
        if (toLowerCase(songArray[i]->title) == toLowerCase(title)) {
            cout << "Found: " << songArray[i]->title << " by " << songArray[i]->artist << endl;
            return;
        }
    }
    cout << "Song not found.\n";
}

//-----------------------------------------
// Binary Search
//-----------------------------------------
void bubbleSortByTitle() {
    cout << "Sorting songs by title...\n";
    for (int i = 0; i < songCount - 1; i++) {
        for (int j = 0; j < songCount - i - 1; j++) {
            if (toLowerCase(songArray[j]->title) > toLowerCase(songArray[j + 1]->title)) {
                swap(songArray[j], songArray[j + 1]);
            }
        }
    }
    cout << "Songs sorted by title.\n";
}

void binarySearchByTitle(string title) {
    int low = 0, high = songCount - 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        string midTitle = toLowerCase(songArray[mid]->title);
        if (midTitle == toLowerCase(title)) {
            cout << "Found: " << songArray[mid]->title << " by " << songArray[mid]->artist << endl;
            return;
        } else if (midTitle < toLowerCase(title)) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    cout << "Song not found.\n";
}

//-----------------------------------------
// Sorting Algorithms
//-----------------------------------------
void selectionSortByLength() {
    for (int i = 0; i < songCount - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < songCount; j++) {
            if (songArray[j]->length < songArray[minIdx]->length) {
                minIdx = j;
            }
        }
        if (minIdx != i)
            swap(songArray[i], songArray[minIdx]);
    }
    cout << "Songs sorted by length using Selection Sort.\n";
    
    // Display sorted songs
    cout << "\n=== Songs Sorted by Length ===\n";
    for (int i = 0; i < songCount; i++) {
        cout << (i + 1) << ". " << songArray[i]->title << " by " << songArray[i]->artist 
             << " (" << songArray[i]->length << " seconds)\n";
    }
}

void insertionSortByYear() {
    for (int i = 1; i < songCount; i++) {
        Song* key = songArray[i];
        int j = i - 1;
        while (j >= 0 && songArray[j]->year > key->year) {
            songArray[j + 1] = songArray[j];
            j--;
        }
        songArray[j + 1] = key;
    }
    cout << "Songs sorted by year using Insertion Sort.\n";
    
    // Display sorted songs
    cout << "\n=== Songs Sorted by Year ===\n";
    for (int i = 0; i < songCount; i++) {
        cout << (i + 1) << ". " << songArray[i]->title << " by " << songArray[i]->artist 
             << " (Year: " << songArray[i]->year << ")\n";
    }
}

void merge(Song* arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    Song* L[n1], *R[n2];
    for (int i = 0; i < n1; i++) L[i] = arr[left + i];
    for (int i = 0; i < n2; i++) R[i] = arr[mid + 1 + i];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (toLowerCase(L[i]->artist) <= toLowerCase(R[j]->artist)) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSortByArtist(Song* arr[], int left, int right) {
    if (left < right) {
        int mid = (left + right) / 2;
        mergeSortByArtist(arr, left, mid);
        mergeSortByArtist(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

void callMergeSort() {
    mergeSortByArtist(songArray, 0, songCount - 1);
    cout << "Songs sorted by artist using Merge Sort.\n";
    
    // Display sorted songs
    cout << "\n=== Songs Sorted by Artist ===\n";
    for (int i = 0; i < songCount; i++) {
        cout << (i + 1) << ". " << songArray[i]->title << " by " << songArray[i]->artist 
             << " (Genre: " << songArray[i]->genre << ")\n";
    }
}

//-----------------------------------------
// Hashing
//-----------------------------------------
int hashFunc(string key) {
    int sum = 0;
    for (char c : key) sum += c;
    return sum % HASH_TABLE_SIZE;
}

void insertHashLinear(Song* song) {
    int index = hashFunc(song->title);
    int original = index;
    while (hashTable[index] != NULL) {
        index = (index + 1) % HASH_TABLE_SIZE;
        if (index == original) return;
    }
    hashTable[index] = song;
}

void performHashingLinearProbing() {
    // Clear hash table first
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hashTable[i] = NULL;
    }
    
    for (int i = 0; i < songCount; i++) {
        insertHashLinear(songArray[i]);
    }
    cout << "Inserted " << songCount << " songs into hash table using Linear Probing.\n";
    
    // Display hash table contents
    cout << "\n=== Hash Table Contents (Linear Probing) ===\n";
    int displayCount = 0;
    for (int i = 0; i < HASH_TABLE_SIZE && displayCount < 20; i++) {
        if (hashTable[i] != NULL) {
            cout << "Index " << i << ": " << hashTable[i]->title << " by " 
                 << hashTable[i]->artist << " (Hash: " << hashFunc(hashTable[i]->title) << ")\n";
            displayCount++;
        }
    }
    if (displayCount == 20) {
        cout << "... (showing first 20 entries)\n";
    }
    cout << "Total entries in hash table: " << displayCount << "\n";
}

void insertHashChaining(Song* song) {
    int index = hashFunc(song->title);
    Song* newNode = new Song(*song); // Create a copy for chaining
    newNode->next = hashChainingTable[index];
    hashChainingTable[index] = newNode;
}

void performHashingChaining() {
    // Clear hash table first
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        hashChainingTable[i] = NULL;
    }
    
    for (int i = 0; i < songCount; i++) {
        insertHashChaining(songArray[i]);
    }
    cout << "Inserted " << songCount << " songs into hash table using Chaining.\n";
    
    // Display hash table contents
    cout << "\n=== Hash Table Contents (Chaining) ===\n";
    int displayCount = 0;
    int bucketCount = 0;
    for (int i = 0; i < HASH_TABLE_SIZE && displayCount < 20; i++) {
        if (hashChainingTable[i] != NULL) {
            cout << "Bucket " << i << ": ";
            Song* current = hashChainingTable[i];
            int chainLength = 0;
            while (current != NULL && displayCount < 20) {
                if (chainLength > 0) cout << " -> ";
                cout << current->title << " by " << current->artist;
                current = current->next;
                chainLength++;
                displayCount++;
            }
            cout << " (Chain length: " << chainLength << ")\n";
            bucketCount++;
        }
    }
    if (displayCount == 20) {
        cout << "... (showing first 20 entries)\n";
    }
    cout << "Total entries displayed: " << displayCount << "\n";
    cout << "Non-empty buckets: " << bucketCount << "\n";
}

//-----------------------------------------
// GRAPH ALGORITHMS
//-----------------------------------------

// Union-Find helper functions for Kruskal's algorithm
int find(int i) {
    while (i != parent[i]) {
        parent[i] = parent[parent[i]]; // Path compression
        i = parent[i];
    }
    return i;
}

// Dijkstra's Algorithm - Finding shortest mood journey based on song length similarity
void dijkstraMoodJourney() {
    if (songCount == 0) {
        cout << "No songs available for mood journey!\n";
        return;
    }
    
    int dist[MAX_SONGS];
    bool visited[MAX_SONGS] = {false};
    int previous[MAX_SONGS];
    
    // Initialize distances and previous array
    for (int i = 0; i < songCount; i++) {
        dist[i] = INT_MAX;
        previous[i] = -1;
    }
    dist[0] = 0;
    
    cout << "\n=== Dijkstra's Mood-Based Journey ===\n";
    cout << "Starting from: " << songArray[0]->title << " by " << songArray[0]->artist << "\n";
    cout << "Finding shortest paths based on song length differences...\n\n";
    
    for (int i = 0; i < songCount - 1; i++) {
        int u = -1, minDist = INT_MAX;
        
        // Find unvisited vertex with minimum distance
        for (int j = 0; j < songCount; j++) {
            if (!visited[j] && dist[j] < minDist) {
                minDist = dist[j];
                u = j;
            }
        }
        
        if (u == -1) break;
        visited[u] = true;
        
        // Update distances to adjacent vertices (songs of same genre)
        for (int v = 0; v < songCount; v++) {
            if (!visited[v] && songArray[u]->genre == songArray[v]->genre && u != v) {
                int weight = abs(songArray[u]->length - songArray[v]->length);
                if (dist[u] != INT_MAX && dist[u] + weight < dist[v]) {
                    dist[v] = dist[u] + weight;
                    previous[v] = u;
                }
            }
        }
    }
    
    // Display results
    cout << "Shortest mood paths from starting song:\n";
    cout << "----------------------------------------\n";
    int reachableCount = 0;
    for (int i = 1; i < songCount && reachableCount < 8; i++) {
        if (dist[i] != INT_MAX) {
            cout << "To: " << songArray[i]->title << " by " << songArray[i]->artist;
            cout << " [" << songArray[i]->genre << "] - Distance: " << dist[i] << "\n";
            reachableCount++;
        }
    }
    
    if (reachableCount == 0) {
        cout << "No reachable songs found (no songs share genres with starting song).\n";
    }
}

// Prim's Algorithm - Creating minimum spanning tree for genre-hopping tour
void primGenreTour() {
    if (songCount < 2) {
        cout << "Need at least 2 songs for genre tour!\n";
        return;
    }
    
    bool selected[MAX_SONGS] = {false};
    selected[0] = true;
    int edgeCount = 0;
    int totalWeight = 0;
    
    cout << "\n=== Prim's Genre-Hopping Tour ===\n";
    cout << "Creating minimum spanning tree for optimal genre transitions...\n";
    cout << "Starting from: " << songArray[0]->title << " [" << songArray[0]->genre << "]\n\n";
    
    while (edgeCount < songCount - 1) {
        int minEdge = INT_MAX, u = -1, v = -1;
        
        // Find minimum weight edge from selected to unselected vertices
        for (int i = 0; i < songCount; i++) {
            if (selected[i]) {
                for (int j = 0; j < songCount; j++) {
                    if (!selected[j]) {
                        // Calculate weight based on length difference (prefer different genres)
                        int weight = abs(songArray[i]->length - songArray[j]->length);
                        // Add bonus for different genres to encourage genre hopping
                        if (songArray[i]->genre != songArray[j]->genre) {
                            weight = weight / 2; // Make different genres more attractive
                        } else {
                            weight = weight * 2; // Make same genres less attractive
                        }
                        
                        if (weight < minEdge) {
                            minEdge = weight;
                            u = i; 
                            v = j;
                        }
                    }
                }
            }
        }
        
        if (u != -1 && v != -1) {
            cout << "Step " << (edgeCount + 1) << ": " << songArray[u]->title << " [" << songArray[u]->genre << "]";
            cout << " --> " << songArray[v]->title << " [" << songArray[v]->genre << "]";
            cout << " (Weight: " << minEdge << ")\n";
            
            selected[v] = true;
            totalWeight += minEdge;
            edgeCount++;
        } else {
            break;
        }
    }
    
    cout << "\nGenre tour completed!\n";
    cout << "Total edges: " << edgeCount << "\n";
    cout << "Total tour weight: " << totalWeight << "\n";
}


void kruskalBPMOptimization() {
    if (songCount < 2) {
        cout << "Need at least 2 songs for BPM optimization!\n";
        return;
    }
    
    struct Edge {
        int u, v, weight;
        bool operator<(const Edge& other) const {
            return weight < other.weight;
        }
    };
    
    Edge edges[MAX_SONGS * MAX_SONGS];
    int edgeCount = 0;
    
    // Create all possible edges between songs
    for (int i = 0; i < songCount; i++) {
        for (int j = i + 1; j < songCount; j++) {
            edges[edgeCount].u = i;
            edges[edgeCount].v = j;
            edges[edgeCount].weight = abs(songArray[i]->length - songArray[j]->length);
            edgeCount++;
        }
    }
    
    // Initialize Union-Find structure
    for (int i = 0; i < songCount; i++) {
        parent[i] = i;
    }
    
    // Sort edges by weight using bubble sort
    for (int i = 0; i < edgeCount - 1; i++) {
        for (int j = 0; j < edgeCount - i - 1; j++) {
            if (edges[j].weight > edges[j + 1].weight) {
                swap(edges[j], edges[j + 1]);
            }
        }
    }
    
    cout << "\n=== Kruskal's BPM Optimization Tree ===\n";
    cout << "Creating minimum spanning tree based on song length similarities...\n";
    cout << "Connecting songs with most similar BPM/length patterns:\n\n";
    
    int added = 0;
    int totalWeight = 0;
    
    for (int i = 0; i < edgeCount && added < songCount - 1; i++) {
        int u = find(edges[i].u);
        int v = find(edges[i].v);
        
        // If vertices are not in same component, add edge
        if (u != v) {
            parent[u] = v;
            cout << "Connection " << (added + 1) << ": ";
            cout << songArray[edges[i].u]->title << " [" << songArray[edges[i].u]->length << "s]";
            cout << " <--> ";
            cout << songArray[edges[i].v]->title << " [" << songArray[edges[i].v]->length << "s]";
            cout << " (Length diff: " << edges[i].weight << "s)\n";
            
            totalWeight += edges[i].weight;
            added++;
        }
    }
    
    cout << "\nBPM optimization completed!\n";
    cout << "Total connections: " << added << "\n";
    cout << "Total optimization score: " << totalWeight << "\n";
    cout << "Average length difference: " << (double)totalWeight/added << "s\n";
}  // Added missing closing brace here

//-----------------------------------------
// MAIN FUNCTION
//-----------------------------------------
int main() {
    string filename = "songs.csv";
    readFile(filename);
    
    int choice;
    do {
        cout << "\n=== MUSIC LIBRARY MANAGEMENT SYSTEM ===\n";
        cout << "1. View All Songs (Singly Linked List)\n";
        cout << "2. Browse Songs (Doubly Linked List)\n";
        cout << "3. Play Next Song (Queue)\n";
        cout << "4. Show Play History (Stack)\n";
        cout << "5. Search Song by Title (BST)\n";
        cout << "6. Show Shortest Songs (Min Heap)\n";
        cout << "7. Linear Search by Title\n";
        cout << "8. Binary Search by Title (requires sorting first)\n";
        cout << "9. Sort Songs by Length (Selection Sort)\n";
        cout << "10. Sort Songs by Year (Insertion Sort)\n";
        cout << "11. Sort Songs by Artist (Merge Sort)\n";
        cout << "12. Hash Table with Linear Probing\n";
        cout << "13. Hash Table with Chaining\n";
        cout << "14. Dijkstra's Mood-Based Journey\n";
        cout << "15. Prim's Genre-Hopping Tour\n";
        cout << "16. Kruskal's BPM Optimization\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        
        switch (choice) {
            case 1: printSinglyLinkedList(); break;
            case 2: browseDoublyLinkedList(); break;
            case 3: playNextSong(); break;
            case 4: showHistory(); break;
            case 5: searchSongByTitle(); break;
            case 6: showShortestSongsByLength(); break;
            case 7: {
                string title;
                cout << "Enter title to search: ";
                cin.ignore();
                getline(cin, title);
                linearSearchByTitle(title);
                break;
            }
            case 8: {
                bubbleSortByTitle();
                string title;
                cout << "Enter title to search: ";
                cin.ignore();
                getline(cin, title);
                binarySearchByTitle(title);
                break;
            }
            case 9: selectionSortByLength(); break;
            case 10: insertionSortByYear(); break;
            case 11: callMergeSort(); break;
            case 12: performHashingLinearProbing(); break;
            case 13: performHashingChaining(); break;
            case 14: dijkstraMoodJourney(); break;
            case 15: primGenreTour(); break;
            case 16: kruskalBPMOptimization(); break;
            case 0: cout << "Exiting program...\n"; break;
            default: cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 0);
    
    // Clean up memory
    Song* current = headSLL;
    while (current) {
        Song* temp = current;
        current = current->next;
        delete temp;
    }
    
    // Clean up DLL
    current = headDLL;
    while (current) {
        Song* temp = current;
        current = current->next;
        delete temp;
    }
    
    return 0;
}