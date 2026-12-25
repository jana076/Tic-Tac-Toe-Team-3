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

    void playRound() {
        // TODO: reset, loop (display -> move -> checkGameEnd -> switchPlayer), displayResult
    }

public:
    Game() : player1(nullptr), player2(nullptr), currentPlayer(nullptr),
        winner(nullptr), exitRequested(false) {
        srand(static_cast<unsigned int>(time(nullptr)));
    }

    ~Game() {
        deletePlayers();
    }

    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;

    void start() {
        // TODO: loop showMenu -> playRound -> ask "Play again? (y/n): "
    }

    void showMenu() {
        // TODO: print menu, validate 1-4, call setupPvP/setupPvC or set exitRequested
    }

    void setupPvP() {
        // TODO: deletePlayers(), read names (defaults: "Player 1", "Player 2")
    }

    void setupPvC(Difficulty difficulty) {
        // TODO: deletePlayers(), read name (default: "Player 1"), create Human & AI
    }

    void switchPlayer() {
        // TODO: switch currentPlayer between player1 and player2
    }

    void handleHumanMove(Player* player) {
        // TODO (Ethar): loop until valid move or EOF
    }

    void handleAIMove(AIPlayer* aiPlayer) {
        // TODO (Saif): get AI move, place it, print message
    }

    bool checkGameEnd() {
        // TODO: check win BEFORE isFull()
        return false;
    }

    void displayResult() const {
        // TODO: print win or draw message
    }

    void reset() {
        board.reset();
        winner = nullptr;
        currentPlayer = player1;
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
