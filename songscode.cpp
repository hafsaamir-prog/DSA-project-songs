#include <iostream>
#include <fstream>
#include <sstream>
#include <queue>
#include <stack>

using namespace std;

struct Song {
    string title;
    string artist;
    float tempo;
    float loudness;
};

queue<Song> songQueue;
stack<Song> songStack;

void loadFromCSV(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "Failed to open file: " << filename << endl;
        return;
    }

    string line;
    getline(file, line); 

    int count = 0;
    int skipped = 0;

    while (getline(file, line)) {
        stringstream ss(line);
        string title, artist, genre, yearStr, tempoStr, energy, danceability, loudnessStr;

        getline(ss, title, ',');
        getline(ss, artist, ',');
        getline(ss, genre, ',');
        getline(ss, yearStr, ',');
        getline(ss, tempoStr, ',');
        getline(ss, energy, ',');
        getline(ss, danceability, ',');
        getline(ss, loudnessStr, ',');

        if (title.empty() || artist.empty() || tempoStr.empty() || loudnessStr.empty()) {
            skipped++;
            continue;
        }

        try {
            float tempo = stof(tempoStr);
            float loudness = stof(loudnessStr);

            Song song;
            song.title = title;
            song.artist = artist;
            song.tempo = tempo;
            song.loudness = loudness;

            songQueue.push(song);
            songStack.push(song);
            count++;
        } catch (...) {
            skipped++;
        }
    }

    file.close();
    cout << "Songs loaded: " << count << endl;
    cout << "Skipped rows due to errors: " << skipped << endl;
}

void printQueue() {
    cout << "\n--- All Songs (Queue - Original Order) ---\n";
    queue<Song> temp = songQueue;
    if (temp.empty()) {
        cout << "No songs in queue.\n";
        return;
    }

    while (!temp.empty()) {
        Song s = temp.front();
        temp.pop();
        cout << "Title: " << s.title
             << ", Artist: " << s.artist
             << ", Tempo: " << s.tempo
             << ", Loudness: " << s.loudness << endl;
    }
}

void printStack() {
    cout << "\n--- All Songs in Reverse (Stack) ---\n";
    stack<Song> temp = songStack;
    if (temp.empty()) {
        cout << "No songs in stack.\n";
        return;
    }

    while (!temp.empty()) {
        Song s = temp.top();
        temp.pop();
        cout << "Title: " << s.title
             << ", Artist: " << s.artist
             << ", Tempo: " << s.tempo
             << ", Loudness: " << s.loudness << endl;
    }
}

void showSongsByLoudness(float minLoudness) {
    cout << "\n--- Songs with Loudness >= " << minLoudness << " ---\n";
    queue<Song> temp = songQueue;
    bool found = false;

    while (!temp.empty()) {
        Song s = temp.front();
        temp.pop();
        if (s.loudness >= minLoudness) {
            cout << "Title: " << s.title
                 << ", Loudness: " << s.loudness << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No songs found with loudness >= " << minLoudness << endl;
    }
}

int main() {
    loadFromCSV("songs.csv");  // Make sure "songs.csv" is in the same folder

    printQueue();

    // Change this value to adjust the loudness threshold
    showSongsByLoudness(-20.0); 

    printStack();

    return 0;
}
