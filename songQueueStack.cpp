#include <iostream>
#include <fstream>
#include <queue>
#include <stack>
#include <sstream>  

using namespace std;

struct Song {
    string title;
    string artist;
    string genre;
    string year;

};

queue<Song> songQueue;
stack<Song> songStack;
queue<Song> userPlaylistQueue;

void readFile(const string& filename) {
    ifstream file(filename);

    if (!file.is_open()) {
        cout << "Error: Could not open " << filename << endl;
        return;
    }

    int read = 0;
    string header;
    getline(file, header);

    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        Song song;

        getline(ss, song.title, ',');
        getline(ss, song.artist, ',');
        getline(ss, song.genre, ',');
        getline(ss, song.year, ',');

        songQueue.push(song);
        songStack.push(song);
        read++;
    }
    file.close();
    cout << "Successfully loaded " << read << " songs" << endl;
}

string toLowerCase(const string& str) {
    string lower = str;
    for (char& c : lower) {
        c = tolower(c);
    }
    return lower;
}

void searchByTitle(const string& userTitle) {
    bool found = false;
    queue<Song> temp = songQueue;

    while (!temp.empty()) {
        Song song = temp.front();
        if (toLowerCase(song.title) == toLowerCase(userTitle)) {
            cout << "\nYay! Song Found:\n";
            cout << "Title   : " << song.title << endl;
            cout << "Artist  : " << song.artist << endl;
            cout << "Genre   : " << song.genre << endl;
            cout << "Year Realeased: " << song.year << endl;
            found = true;
            break;
        }
        temp.pop();
    }

    if (!found) {
        cout << "Oops! Song titled : " << userTitle << " not found." << endl;
    }
}

bool askRetry(const string& action) {
    char choice;
    cout << "Do you want to " << action << " another song? (y/n): " << endl;
    cin >> choice;
    return (choice == 'y' || choice == 'Y');
}

void addSongToPlaylist() {
    string title;
    do {
        cout << "Enter the title of the song to add to your playlist: ";
        getline(cin >> ws, title);

        stack<Song> tempStack = songStack;
        bool found = false;

        while (!tempStack.empty()) {
            Song song = tempStack.top();
            tempStack.pop();

            if (toLowerCase(song.title) == toLowerCase(title)) {
                userPlaylistQueue.push(song);
                cout << "Song " << song.title << " by " << song.artist << " added to your playlist." << endl;
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Song titled " << title << " not found in your collection." << endl;
        }

    } while (askRetry("add"));
}

void removeSongFromPlaylist() {
    string title;
    do {
        cout << "Enter the title of the song to remove from your playlist: ";
        getline(cin >> ws, title);

        queue<Song> tempQueue;
        bool found = false;

        while (!userPlaylistQueue.empty()) {
            Song song = userPlaylistQueue.front();
            userPlaylistQueue.pop();

            if (!found && toLowerCase(song.title) == toLowerCase(title)) {
                cout << "Removed " << song.title << " from your playlist." << endl;
                found = true;
                continue;
            }

            tempQueue.push(song);
        }

        userPlaylistQueue = tempQueue;

        if (!found) {
            cout << "Song titled " << title << " not found in your Playlist." << endl;
        }

    } while (askRetry("remove"));
}

void displayUserPlaylist() {
    if (userPlaylistQueue.empty()) {
        cout << "OH NO! Your playlist is currently empty." << endl;
        return;
    }

    cout << "**** Your Current Playlist: ****" << endl;

    queue<Song> temp2 = userPlaylistQueue;
    int num = 1;

    while (!temp2.empty()) {
        Song song = temp2.front();
        cout << num << ": " << song.title << endl;
        cout << " by " << song.artist << endl;
        temp2.pop();
        num++;
    }
}

void showSongByYear() {
    if (songStack.empty()) {
        cout << "Song collection is empty. No songs to show." << endl;
        return;
    }

    cout << "Songs in Collection (Latest Realeased First): " << endl;
    cout << "-----------------------------------------" << endl;

    stack<Song> tempStack = songStack;
    int count = 1;

    while (!tempStack.empty()) {
        Song song = tempStack.top();
        cout << count << ": " << song.title << endl;
        cout << " by " << song.artist << endl;
        cout << " released in year " << song.year << endl;
        tempStack.pop();
        count++;
    }

    cout << "-----------------------------------------\n";
}

int main() {
    readFile("songs.csv");

    int choice;
    do {
        cout << "\n===== Welcome to Spotify Database Program Menu =====" << endl;
        cout << "1. Search a specific song details" << endl;
        cout << "2. Add songs to your playlist" << endl;
        cout << "3. Remove songs from your playlist" << endl;
        cout << "4. Show songs latest released " << endl;
        cout << "5. Display all songs in your playlist" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                string userTitle;
                cout << "Enter song title to search its details: ";
                getline(cin >> ws, userTitle);
                searchByTitle(userTitle);
                break;
            }
            case 2:
                addSongToPlaylist();
                break;
            case 3:
                removeSongFromPlaylist();
                break;
            case 4:
                showSongByYear();
                break;
            case 5:
                displayUserPlaylist();
                break;
            case 6:
                cout << "Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 6);

    return 0;
}
