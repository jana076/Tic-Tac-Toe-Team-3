#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <cstdlib>
#include <ctime>

using namespace std;

enum Difficulty { EASY, HARD };

// ==========================================
// 1. Board Class 
// ==========================================
class Board {
private:
    vector<vector<char>> grid;
    const int size;

public:
    Board(int size = 3) : grid(size, vector<char>(size, ' ')), size(size) {}

    void display() const {
        // TODO: print board with 1-based row & col headers and borders
    }

    bool isValidMove(int row, int col) const {
        // TODO: check bounds first, then check if cell is ' '
        return false;
    }

    bool makeMove(int row, int col, char symbol) {
        // TODO: reuse isValidMove(), place symbol, return true
        return false;
    }

    bool checkWin(char symbol) const {
        // TODO: check rows, cols, both diagonals (ignore if symbol == ' ')
        return false;
    }

    bool isFull() const {
        // TODO: return true if no ' ' cells left
        return false;
    }

    char getCell(int row, int col) const {
        // TODO: return cell or ' ' if out of range
        return ' ';
    }

    void reset() {
        // TODO: set all cells back to ' '
    }

    int getSize() const {
        return size;
    }
};

// ==========================================
// 2. Player & HumanPlayer 
// ==========================================
class Player {
protected:
    string name;
    char symbol;

public:
    Player(const string& name, char symbol) : name(name), symbol(symbol) {}
    virtual ~Player() {}

    string getName() const { return name; }
    char getSymbol() const { return symbol; }
    void setName(const string& name) { this->name = name; }

    virtual void getMove(int& row, int& col) = 0;
};

class HumanPlayer : public Player {
public:
    HumanPlayer(const string& name, char symbol) : Player(name, symbol) {}

    void getMove(int& row, int& col) override {
        // TODO: read line with getline, parse 2 ints with istringstream
        // convert 1-based to 0-based; set -1, -1 on invalid input or EOF

        string line;
        
        if(!getline(cin, line)) {
            row = -1;
            col = -1;
            return;
        }
        
        istringstream iss(line);
        string extra;

        if (!(iss >> row >> col) || (iss >> extra)) {
            row = -1;
            col = -1;
            return;
        }
        

        // Converted to 0-based indexing
        row -= 1;
        col-=1;
    }
};

// ==========================================
// 3. AIPlayer Class 
// ==========================================
class AIPlayer : public Player {
private:
    Difficulty difficulty;

    int minimax(const Board& board, bool isMaximizing) const {
        // TODO: recursive minimax on copies of the board
        return 0;
    }

public:
    AIPlayer(const string& name, char symbol, Difficulty difficulty)
        : Player(name, symbol), difficulty(difficulty) {
    }

    void setDifficulty(Difficulty newDifficulty) {
        difficulty = newDifficulty;
    }

    void getMove(int& row, int& col) override {
        // Not used directly; Game calls getRandomMove / getBestMove
        row = -1;
        col = -1;
    }

    void getRandomMove(const Board& board, int& row, int& col) const {
        // TODO: collect empty cells, pick random one; (-1, -1) if full
        row = -1;
        col = -1;
    }

    int evaluateBoard(const Board& board) const {
        // TODO: +10 if AI wins, -10 if opponent wins, 0 otherwise
        return 0;
    }

    void getBestMove(Board& board, int& row, int& col) const {
        // TODO: scan row-major, copy board, call minimax, use strict '>'
        row = -1;
        col = -1;
    }
};

// ==========================================
// 4. Game Class 
// ==========================================
class Game {
private:
    Board board;
    Player* player1;
    Player* player2;
    Player* currentPlayer;
    Player* winner;
    bool exitRequested;

    void deletePlayers() {
        delete player1;
        delete player2;
        player1 = nullptr;
        player2 = nullptr;
        currentPlayer = nullptr;
        winner = nullptr;
    }

    void switchPlayer() {
        if (currentPlayer == player1) {
            currentPlayer = player2;
        }
        else {
            currentPlayer = player1;
        }
    }

    bool checkGameEnd() {
        if (board.checkWin(currentPlayer->getSymbol())) {
            winner = currentPlayer;
            return true;
        }
        if (board.isFull()) {
            winner = nullptr;
            return true;
        }
        return false;
    }

    void displayResult() const {
        if (winner != nullptr) {
            cout << "\nCongratulations, " << winner->getName()
                << " (" << winner->getSymbol() << ") wins!\n";
        }
        else {
            cout << "\nIt's a draw!\n";
        }
    }

    void handleHumanMove(Player* player) {
        int row = -1;
        int col = -1;
        while (true) {
            cout << player->getName() << " (" << player->getSymbol()
                << "), enter row and column (1-3): ";
            player->getMove(row, col);

            if (cin.eof()) {
                exitRequested = true;
                return;
            }
            if (row < 0 || row >= board.getSize() || col < 0 || col >= board.getSize()) {
                cout << "Invalid input. Please enter two numbers between 1 and 3.\n";
                continue;
            }
            if (!board.isValidMove(row, col)) {
                cout << "That cell is already taken. Try again.\n";
                continue;
            }
            board.makeMove(row, col, player->getSymbol());
            return;
        }
    }
    void handleAIMove(AIPlayer* aiPlayer) {
        int row = -1;
        int col = -1;

        if (aiPlayer->getDifficulty() == EASY) {
            aiPlayer->getRandomMove(board, row, col);
        }
        else {
            aiPlayer->getBestMove(board, row, col);
        }

        if (row != -1 && col != -1) {
            board.makeMove(row, col, aiPlayer->getSymbol());
            cout << aiPlayer->getName() << " (" << aiPlayer->getSymbol()
                << ") plays row " << (row + 1)
                << ", column " << (col + 1) << "\n";
        }
    }
    void setupPvP() {
        deletePlayers();
        string name1, name2;

        cout << "Enter Player 1 name (X): ";
        getline(cin, name1);
        if (name1.empty()) name1 = "Player 1";

        cout << "Enter Player 2 name (O): ";
        getline(cin, name2);
        if (name2.empty()) name2 = "Player 2";

        player1 = new HumanPlayer(name1, 'X');
        player2 = new HumanPlayer(name2, 'O');
        currentPlayer = player1;
        winner = nullptr;
    }
    void setupPvC(Difficulty difficulty) {
        deletePlayers();
        string name1;

        cout << "Enter your name (X): ";
        getline(cin, name1);
        if (name1.empty()) name1 = "Player 1";

        player1 = new HumanPlayer(name1, 'X');
        player2 = new AIPlayer("Computer", 'O', difficulty);
        currentPlayer = player1;
        winner = nullptr;
    }
    void showMenu() {
        while (!exitRequested) {
            cout << "\n=== Tic-Tac-Toe ===\n"
                << "1. Player vs Player\n"
                << "2. Player vs Computer (Easy)\n"
                << "3. Player vs Computer (Hard)\n"
                << "4. Exit\n"
                << "Choose an option (1-4): ";

            string line;
            if (!getline(cin, line)) {
                exitRequested = true;
                return;
            }

            if (line == "1") {
                setupPvP();
                return;
            }
            else if (line == "2") {
                setupPvC(EASY);
                return;
            }
            else if (line == "3") {
                setupPvC(HARD);
                return;
            }
            else if (line == "4") {
                exitRequested = true;
                return;
            }
            else {
                cout << "Invalid choice. Please select 1-4.\n";
            }
        }
    }

    void reset() {
        board.reset();
        winner = nullptr;
        currentPlayer = player1;
    }

    void playRound() {
        reset();
        board.display();

        while (!exitRequested) {
            AIPlayer* ai = dynamic_cast<AIPlayer*>(currentPlayer);
            if (ai != nullptr) {
                handleAIMove(ai);
            }
            else {
                handleHumanMove(currentPlayer);
            }
            if (exitRequested) return;
            board.display();
            if (checkGameEnd()) {
                displayResult();
                return;
            }
            switchPlayer();
        }
    }

public:
    Game() : board(3), player1(nullptr), player2(nullptr),
        currentPlayer(nullptr), winner(nullptr), exitRequested(false) {
        srand(static_cast<unsigned int>(time(nullptr)));
    }
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    ~Game() {
        deletePlayers();
    }
    void start() {
        while (!exitRequested) {
            showMenu();
            if (exitRequested) break;
            bool playAgain = true;
            while (playAgain && !exitRequested) {
                playRound();
                if (exitRequested) break;
                while (true) {
                    cout << "Play again? (y/n): ";
                    string ans;
                    if (!getline(cin, ans)) {
                        exitRequested = true;
                        break;
                    }
                    if (ans == "y" || ans == "Y") {
                        playAgain = true;
                        break;
                    }
                    else if (ans == "n" || ans == "N") {
                        playAgain = false;
                        break;
                    }
                    else {
                        cout << "Please enter y or n.\n";
                    }
                }
            }
        }
        cout << "Thanks for playing!\n";
    }
};

// ==========================================
// 5. Main & Tests 
// ==========================================
#ifdef RUN_TESTS
int main() {
    // TODO: add the 14 verification tests from Section 9
    cout << "Tests not implemented yet." << endl;
    return 0;
}
#else
int main() {
    Game game;
    game.start();
    return 0;
}
#endif
