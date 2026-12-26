1#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>
using namespace std;

const int LEVELS = 6;
const int TOP = 5;
const char* SCORE_FILE = "scores.txt";

struct Level  { string title, question, answer, hint; };
struct Player { string name; int lives; int score; };
struct Record { string name; int score; };

// ---------- Safe input ----------
string readLine() {
    string s;
    if (!getline(cin, s)) {          // input closed: stop, don't loop forever
        cout << "\nGoodbye!\n";
        exit(0);
    }
    size_t a = s.find_first_not_of(" \t\r");
    if (a == string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r");
    return s.substr(a, b - a + 1);
}

string toLower(string s) {
    for (size_t i = 0; i < s.length(); i++)
        s[i] = tolower((unsigned char)s[i]);
    return s;
}

int readChoice(int low, int high) {
    while (true) {
        string s = readLine();
        if (s.length() == 1 && s[0] >= '0' + low && s[0] <= '0' + high)
            return s[0] - '0';
        cout << "Please enter a number from " << low << " to " << high << ": ";
    }
}

// ---------- File handling ----------
int loadScores(Record list[]) {
    ifstream in(SCORE_FILE);
    int count = 0;
    while (count < TOP && in >> list[count].score) {
        in.ignore();
        getline(in, list[count].name);
        count++;
    }
    return count;
}

void saveScore(const Player* p) {
    Record list[TOP + 1];
    int count = loadScores(list);
    int pos = count;
    while (pos > 0 && p->score > list[pos - 1].score) {
        list[pos] = list[pos - 1];
        pos--;
    }
    list[pos].name = p->name;
    list[pos].score = p->score;
    if (count < TOP) count++;

    ofstream out(SCORE_FILE);
    if (!out) {
        cout << "Could not save the score.\n";
        return;
    }
    for (int i = 0; i < count; i++)
        out << list[i].score << " " << list[i].name << "\n";
}

void showScores() {
    Record list[TOP];
    int count = loadScores(list);
    cout << "\n--- BEST SCORES ---\n";
    if (count == 0) cout << "No scores yet.\n";
    for (int i = 0; i < count; i++)
        cout << i + 1 << ". " << list[i].name << " - " << list[i].score << "\n";
}

// ---------- Game ----------
string number(int n) { return to_string(n); }

// New numbers each game, so the codes can't be memorised
void buildLevels(Level lv[]) {
    lv[0] = {"The Office Door",
             "Riddle on the door: I have keys but open no locks. What am I?",
             "keyboard", "You type on it. (One word, not 'piano')"};

    int a = rand() % 3 + 1, b = a + 2, c = a + b;
    lv[1] = {"The Safe Code",
             "Find the 3-digit code. The first digit is " + number(a) +
             ". The second is 2 more than the first. The third is the first two added.",
             number(a * 100 + b * 10 + c), "Work out one digit at a time."};

    int x = rand() % 8 + 5, y = rand() % 8 + 3, z = rand() % 20 + 1;
    lv[2] = {"The Maths Lock",
             "What is " + number(x) + " x " + number(y) + " + " + number(z) + " ?",
             number(x * y + z), "Multiply first, then add."};

    int s = rand() % 5 + 1;
    lv[3] = {"The Pattern Wheel",
             "Next number: " + number(s) + ", " + number(s + 2) + ", " +
             number(s + 6) + ", " + number(s + 12) + ", ?",
             number(s + 20), "Look at the gaps between the numbers."};

    lv[4] = {"The Scrambled Note",
             "Unscramble the teacher's secret word: NOSSEL",
             "lesson", "It happens in a classroom."};

    lv[5] = {"The Final Drawer",
             "Three drawers: red, blue, green. Only ONE label is true.\n"
             "Red: 'The phone is here.'  Blue: 'The phone is not here.'\n"
             "Green: 'The phone is not in the red drawer.'\n"
             "Which drawer has the phone?",
             "blue", "Try each drawer and count the true labels."};
}

bool playLevel(const Level* lv, Player* p, int levelNo) {
    bool hintUsed = false;
    cout << "\n=== Level " << levelNo << ": " << lv->title << " ===\n";
    cout << lv->question << "\n";

    while (p->lives > 0) {
        cout << "Lives: ";
        for (int i = 0; i < p->lives; i++) cout << "<3 ";
        cout << "  Score: " << p->score << "\nAnswer (or 'hint'): ";

        string ans = toLower(readLine());
        if (ans.empty()) {
            cout << "You typed nothing. No life lost.\n";
        } else if (ans == "hint") {
            cout << "Hint: " << lv->hint << "\n";
            if (!hintUsed) p->score -= 20;     // charged once per level
            hintUsed = true;
        } else if (ans == lv->answer) {
            p->score += 100;
            cout << "Correct!\n";
            return true;
        } else {
            p->lives--;
            cout << "Wrong! You lost a heart.\n";
        }
    }
    return false;
}

void playGame() {
    Player player = {"", 3, 0};
    cout << "\nEnter your name: ";
    player.name = readLine();
    while (player.name.empty() || player.name.length() > 20) {
        cout << "Name must be 1 to 20 characters: ";
        player.name = readLine();
    }

    Level levels[LEVELS];
    buildLevels(levels);
    cout << "\nThe teacher locked your phone in his office safe. Get it back!\n";

    int done = 0;
    while (done < LEVELS && playLevel(&levels[done], &player, done + 1))
        done++;

    if (done == LEVELS) {
        player.score += player.lives * 50;
        cout << "\n*** YOU GOT YOUR PHONE BACK! ***\n";
    } else {
        cout << "\nGAME OVER. The teacher caught you. Start again from Level 1.\n";
    }
    cout << "Final score: " << player.score << "\n";
    saveScore(&player);
}

int main() {
    srand((unsigned)time(0));
    int choice;
    do {
        cout << "\n===== THE GREAT PHONE ESCAPE =====\n"
             << "1. Play\n2. How to play\n3. Best scores\n0. Exit\n"
             << "Choose: ";
        choice = readChoice(0, 3);
        if (choice == 1) playGame();
        else if (choice == 2)
            cout << "\nSolve 6 levels with 3 lives. Each level: +100. Hint: -20.\n"
                 << "Each life left at the end: +50.\n";
        else if (choice == 3) showScores();
    } while (choice != 0);
    cout << "Goodbye!\n";
    return 0;
}
