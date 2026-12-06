
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <time.h>
#include <cstdlib>
#include <cctype>
using namespace std;

void printmessage(string message, bool printTop = true, bool printBottom = true) {
    if (printTop) {
        cout << "+------------------------------------------------+" << endl;
        cout << "| ";
    }
    else {
        cout << "|";
    }
    bool front = true;
    for (int i = message.length(); i < 48; i++) {
        if (front) {
            message = " " + message;
        }
        else {
            message = message + " ";
        }

        front = !front;
    }
    cout << message.c_str();

    if (printBottom) {
        cout << " |" << endl;
        cout << "+------------------------------------------------+" << endl;
    }
    else {
        cout << "|" << endl;
    }
}

void DrawHangman(int guessCount = 0) {
    if (guessCount >= 1) {
        printmessage("|", false, false);
    }
    else {
        printmessage("", false, false);
    }

    if (guessCount >= 2) {
        printmessage("|", false, false);
    }
    else {
        printmessage(" ", false, false);
    }

    if (guessCount >= 3) {
        printmessage("0", false, false);
    }
    else {
        printmessage("", false, false);
    }

    if (guessCount == 4) {
        printmessage("/  ", false, false);
    }
    else if (guessCount == 5) {
        printmessage("/| ", false, false);
    }
    else if (guessCount >= 6) {
        printmessage("/|\\", false, false);
    }
    else {
        printmessage("", false, false);
    }

    if (guessCount >= 7) {
        printmessage("|", false, false);
    }
    else {
        printmessage("", false, false);
    }

    if (guessCount == 8) {
        printmessage("/", false, false);
    }
    else if (guessCount >= 9) {
        printmessage("/ \\", false, false);
    }
    else {
        printmessage("", false, false);
    }
}

void printletter(string input, char from, char to) {
    string s;
    for (char i = from;i <= to;i++) {
        if (input.find(i) == string::npos) {
            s += i;
            s += " ";
        }
        else
            s += "  ";
    }
    printmessage(s, false, false);
}

void printavailableletters(string taken) {
    printmessage("Available letters");
    printletter(taken, 'A', 'M');
    printletter(taken, 'N', 'Z');
}

bool printwordandcheckwin(string word, string guessed) {
    bool won = true;
    string s;
    for (int i = 0;i < word.length();i++) {
        if (guessed.find(word[i]) == string::npos) {
            won = false;
            s += "_ ";
        }
        else {
            s += word[i];
            s += " ";
        }
    }
    printmessage(s, false);
    return won;
}

string loadrandomword(string path) {
    int linecount = 0;
    string word;
    vector<string> v;
    ifstream reader(path);
    if (reader.is_open()) {
        while (std::getline(reader, word)) {
            if (!word.empty()) {
                v.push_back(word);
            }
        }

        if (!v.empty()) {
            int randomline = rand() % v.size();
            word = v.at(randomline);
        }
        else {
            word = "";
        }

        reader.close();
    }
    return word;
}

int triesleft(string word, string guessed) {
    int error = 0;
    for (int i = 0;i < guessed.length();i++) {
        if (word.find(guessed[i]) == string::npos)
            error++;
    }
    return error;
}

int main() {
    srand(time(0));
    string guesses = "";
    string wordtoguess;

    wordtoguess = loadrandomword("hangman_words.txt.txt");

    if (wordtoguess.empty()) {
        cout << "Unable to load words from the file." << endl;
        cout << "Check the file path and file name." << endl;
        system("pause");
        return 1;
    }

    int tries = 0;
    bool win = false;
    do {
        system("cls");
        printmessage("HANGMAN");
        DrawHangman(tries);
        printavailableletters(guesses);
        printmessage("Guess the word");
        win = printwordandcheckwin(wordtoguess, guesses);

        if (win)
            break;

        char x;
        cout << ">";
        cin >> x;

        x = toupper(x);

        if (x >= 'A' && x <= 'Z') {
            if (guesses.find(x) == string::npos)
                guesses += x;
        }

        tries = triesleft(wordtoguess, guesses);
    } while (tries < 9);

    if (win)
        printmessage("YOU WON");
    else
        printmessage("GAME OVER");

    system("pause");

    /*
    cout << R"(
 +------------------------------------------------+
 |                    HANG MAN                    |
 |                                                |
 +------------------------------------------------+
 |                     |                          |
 |                     |                          |
 |                     O                          |
 |                    /|\                         |
 |                    / \                         |
 |                 +-------+                      |
 |                 |       |                      |
 +------------------------------------------------+
 |              Available letters                 |
 +------------------------------------------------+
 |           A B C D E F G H I J K L M            |
 |           N O P Q R S T U V W X Y Z            |
 +------------------------------------------------+
 |                  Guess the word                |
 +------------------------------------------------+
 |    _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _ _   |
 +------------------------------------------------+
 )";
 */

    getchar();
    return 0;
}
