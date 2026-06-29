#include <iostream>
#include <fstream>
#include <vector>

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

// Read matches
vector<Match> readMatches() {

    vector<Match> matches;

    ifstream file("matches.txt");

    if (!file.is_open()) {

        cout << RED
             << "Cannot open matches.txt"
             << RESET << endl;

        return matches;
    }

    string p1;
    string p2;
    string date;

    int s1;
    int s2;

    while (
        file
        >> p1
        >> s1
        >> s2
        >> p2
        >> date
    ) {

        matches.push_back(
            Match(
                p1,
                s1,
                s2,
                p2,
                date
            )
        );
    }

    file.close();

    return matches;
}

// View rankings
void viewRankings() {

    ifstream file("ranking.txt");

    if (!file.is_open()) {

        cout << RED
             << "Ranking file not found!"
             << RESET << endl;

        return;
    }

    string name;
    int points;

    cout << CYAN
         << "\n===== RANKINGS =====\n\n"
         << RESET;

    while (
        file
        >> name
        >> points
    ) {

        cout
            << GREEN << name << RESET
            << " -> "
            << YELLOW << points << " pts"
            << RESET
            << endl;
    }

    file.close();
}

// Search player
void searchPlayer(string playerName) {

    vector<Match> matches =
        readMatches();

    bool found = false;

    cout << CYAN
         << "\n===== PLAYER SEARCH =====\n\n"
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
             << RESET
             << endl;
    }
}

// Player history
void playerHistory(string playerName) {

    vector<Match> matches =
        readMatches();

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
             << RESET
             << endl;
    }
}

// Search by date
void searchDate(string targetDate) {

    vector<Match> matches =
        readMatches();

    bool found = false;

    cout << CYAN
         << "\n===== DATE SEARCH =====\n\n"
         << RESET;

    for (Match m : matches) {

        if (m.date == targetDate) {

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
             << "No matches found!"
             << RESET
             << endl;
    }
}

// MAIN
int main(int argc, char* argv[]) {

    if (argc < 2) {

        cout << RED
             << "No command provided!"
             << RESET
             << endl;

        return 0;
    }

    string command = argv[1];

    // view rankings
    if (
        command == "view_rankings"
    ) {

        viewRankings();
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

    // search date
    else if (
        command == "search_date"
        &&
        argc == 3
    ) {

        searchDate(argv[2]);
    }

    else {

        cout << RED
             << "Invalid command!"
             << RESET
             << endl;
    }

    return 0;
}