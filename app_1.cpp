#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

// Colors
#define RED "\033[1;31m"
#define GREEN "\033[1;32m"
#define CYAN "\033[1;36m"
#define YELLOW "\033[1;33m"
#define RESET "\033[0m"

// Match class
class Match {

public:

    string player1;
    int score1;
    int score2;
    string player2;
    string date;

    Match(
        string p1,
        int s1,
        int s2,
        string p2,
        string d
    ) {

        player1 = p1;
        score1 = s1;
        score2 = s2;
        player2 = p2;
        date = d;
    }
};

// Read matches from file
vector<Match> readMatches() {

    vector<Match> matches;

    ifstream file("matches.txt");

    if (!file.is_open()) {

        cout << RED
             << "Error opening matches.txt"
             << RESET << endl;

        return matches;
    }

    string p1, p2, date;
    int s1, s2;

    
    // Reads ALL 5 values correctly
    while (
        file
        >> p1
        >> s1
        >> s2
        >> p2
        >> date
    ) {

        matches.push_back(
            Match(p1, s1, s2, p2, date)
        );
    }

    file.close();

    return matches;
}

// Add match
void addMatch(
    string p1,
    int s1,
    int s2,
    string p2,
    string date
) {

    ofstream file("matches.txt", ios::app);

    if (!file.is_open()) {

        cout << RED
             << "Cannot open file!"
             << RESET << endl;

        return;
    }

    file
        << p1 << " "
        << s1 << " "
        << s2 << " "
        << p2 << " "
        << date
        << endl;

    file.close();

    cout << GREEN
         << "Match added successfully!"
         << RESET << endl;
}

// View matches
void viewMatches() {

    vector<Match> matches = readMatches();

    cout << CYAN
         << "\n===== MATCHES =====\n\n"
         << RESET;

    if (matches.empty()) {

        cout << RED
             << "No matches found!"
             << RESET << endl;

        return;
    }

    for (Match m : matches) {

        cout
            << GREEN << m.player1 << RESET
            << " "
            << YELLOW << m.score1 << RESET
            << " - "
            << YELLOW << m.score2 << RESET
            << " "
            << GREEN << m.player2 << RESET
            << " | "
            << CYAN << m.date << RESET
            << endl;
    }
}

// Search player
void searchPlayer(string playerName) {

    vector<Match> matches = readMatches();

    bool found = false;

    cout << CYAN
         << "\n===== SEARCH RESULTS =====\n\n"
         << RESET;

    for (Match m : matches) {

        if (
            m.player1 == playerName
            ||
            m.player2 == playerName
        ) {

            found = true;

            cout
                << GREEN << m.player1 << RESET
                << " "
                << YELLOW << m.score1 << RESET
                << " - "
                << YELLOW << m.score2 << RESET
                << " "
                << GREEN << m.player2 << RESET
                << " | "
                << CYAN << m.date << RESET
                << endl;
        }
    }

    if (!found) {

        cout << RED
             << "Player not found!"
             << RESET << endl;
    }
}

// Player history
void playerHistory(string playerName) {

    vector<Match> matches = readMatches();

    bool found = false;

    cout << CYAN
         << "\n===== PLAYER HISTORY =====\n\n"
         << RESET;

    for (Match m : matches) {

        if (
            m.player1 == playerName
            ||
            m.player2 == playerName
        ) {

            found = true;

            cout
                << GREEN << m.player1 << RESET
                << " "
                << YELLOW << m.score1 << RESET
                << " - "
                << YELLOW << m.score2 << RESET
                << " "
                << GREEN << m.player2 << RESET
                << " | "
                << CYAN << m.date << RESET
                << endl;
        }
    }

    if (!found) {

        cout << RED
             << "No history found!"
             << RESET << endl;
    }
}

// Generate ranking
void generateRanking() {

    vector<Match> matches = readMatches();

    vector<pair<string, int>> ranking;

    for (Match m : matches) {

        bool found1 = false;
        bool found2 = false;

        // Winner gets 3 points
        int points1 = 0;
        int points2 = 0;

        if (m.score1 > m.score2) {

            points1 = 3;
        }
        else {

            points2 = 3;
        }

        // player1
        for (int i = 0; i < ranking.size(); i++) {

            if (ranking[i].first == m.player1) {

                ranking[i].second += points1;
                found1 = true;
                break;
            }
        }

        if (!found1) {

            ranking.push_back(
                {m.player1, points1}
            );
        }

        // player2
        for (int i = 0; i < ranking.size(); i++) {

            if (ranking[i].first == m.player2) {

                ranking[i].second += points2;
                found2 = true;
                break;
            }
        }

        if (!found2) {

            ranking.push_back(
                {m.player2, points2}
            );
        }
    }

    sort(
        ranking.begin(),
        ranking.end(),
        [](pair<string,int> a, pair<string,int> b) {

            return a.second > b.second;
        }
    );

    ofstream file("ranking.txt");

    for (auto p : ranking) {

        file
            << p.first
            << " "
            << p.second
            << endl;
    }

    file.close();

    cout << GREEN
         << "Ranking generated successfully!"
         << RESET << endl;

    cout << CYAN
         << "\n===== RANKING =====\n\n"
         << RESET;

    for (auto p : ranking) {

        cout
            << GREEN << p.first << RESET
            << " -> "
            << YELLOW << p.second << " pts"
            << RESET
            << endl;
    }
}

// Main
int main(int argc, char* argv[]) {

    if (argc < 2) {

        cout << RED
             << "No command provided!"
             << RESET << endl;

        return 0;
    }

    string command = argv[1];

    // view matches
    if (command == "view_matches") {

        viewMatches();
    }

    // add match
    else if (
        command == "add_match"
        &&
        argc == 7
    ) {

        addMatch(
            argv[2],
            stoi(argv[3]),
            stoi(argv[4]),
            argv[5],
            argv[6]
        );
    }

    // search player
    else if (
        command == "search_player"
        &&
        argc == 3
    ) {

        searchPlayer(argv[2]);
    }

    // player history
    else if (
        command == "player_history"
        &&
        argc == 3
    ) {

        playerHistory(argv[2]);
    }

    // generate ranking
    else if (
        command == "generate_ranking"
    ) {

        generateRanking();
    }

    else {

        cout << RED
             << "Invalid command!"
             << RESET << endl;
    }

    return 0;
}