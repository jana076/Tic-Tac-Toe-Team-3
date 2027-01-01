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
        cout << "   ";
    for (int c = 0; c < size; ++c) {
        cout << c + 1 << "   ";
    }
    cout << '\n';
    for (int r = 0; r < size; ++r) {
        cout << r + 1 << "  ";

        for (int c = 0; c < size; ++c) {
            cout << grid[r][c];

            if (c < size - 1) {
                cout << " | ";
            }
        }
        cout << '\n';
        if (r < size - 1) {
            cout << "   ";
            for (int c = 0; c < size; ++c) {
                cout << "---";
                if (c < size - 1) {
                    cout << "+";
                }
            }
            cout << '\n';
        }
    }
}


    bool isValidMove(int row, int col) const {
        if (row < 0 || row >= size || col < 0 || col >= size) {
        return false;
    }   
     return grid[row][col] == ' ';
    }



    bool makeMove(int row, int col, char symbol) {
        if (!isValidMove(row, col)) {
        return false;
    }

    grid[row][col] = symbol;
    return true;
}
    bool checkWin(char symbol) const {
       if (symbol == ' ') {
        return false;
    }
    for (int r = 0; r < size; ++r) {
        bool rowWin = true;

        for (int c = 0; c < size; ++c) {
            if (grid[r][c] != symbol) {
                rowWin = false;
                break;
            }
        }
        if (rowWin) {
            return true;
        }
    }
     for (int c = 0; c < size; ++c) {
        bool colWin = true;

        for (int r = 0; r < size; ++r) {
            if (grid[r][c] != symbol) {
                colWin = false;
                break;
            }
        }

        if (colWin) {
            return true;
        }
    }
bool mainDiagonalWin = true;

    for (int i = 0; i < size; ++i) {
        if (grid[i][i] != symbol) {
            mainDiagonalWin = false;
            break;
        }
    }

    if (mainDiagonalWin) {
        return true;
    }
    bool otherDiagonalWin = true;

    for (int i = 0; i < size; ++i) {
        if (grid[i][size - 1 - i] != symbol) {
            otherDiagonalWin = false;
            break;
        }
    }

    return otherDiagonalWin;
}

    bool isFull() const {
        for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            if (grid[r][c] == ' ') {
                return false;
            }
        }
    }

    return true;
}
    
    char getCell(int row, int col) const {
        if (row < 0 || row >= size || col < 0 || col >= size) {
        return ' ';
    }

    return grid[row][col];
}

    void reset() {
        for (int r = 0; r < size; ++r) {
        for (int c = 0; c < size; ++c) {
            grid[r][c] = ' ';
        }
    }
}
    

    int getSize() const {
        return size;}
        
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
        int score = evaluateBoard(board);
        if (score == 10 || score == -10) {
            return score;
        }
        if (board.isFull()) {
            return 0;
        }

        int n = board.getSize();
        char opponentSymbol = (symbol == 'X') ? 'O' : 'X';

        if (isMaximizing) {
            int bestScore = -1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.isValidMove(r, c)) {
                        Board nextBoard = board;
                        nextBoard.makeMove(r, c, symbol);
                        int currentScore = minimax(nextBoard, false);
                        if (currentScore > bestScore) {
                            bestScore = currentScore;
                        }
                    }
                }
            }
            return bestScore;
        } else {
            int bestScore = 1000;
            for (int r = 0; r < n; ++r) {
                for (int c = 0; c < n; ++c) {
                    if (board.isValidMove(r, c)) {
                        Board nextBoard = board;
                        nextBoard.makeMove(r, c, opponentSymbol);
                        int currentScore = minimax(nextBoard, true);
                        if (currentScore < bestScore) {
                            bestScore = currentScore;
                        }
                    }
                }
            }
            return bestScore;
        }
    }

public:
    AIPlayer(const string& name, char symbol, Difficulty difficulty)
        : Player(name, symbol), difficulty(difficulty) {
    }

    Difficulty getDifficulty() const {
        return difficulty;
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
        vector<pair<int, int>> emptyCells;
        int n = board.getSize();

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.isValidMove(r, c)) {
                    emptyCells.push_back({r, c});
                }
            }
        }

        if (emptyCells.empty()) {
            row = -1;
            col = -1;
            return;
        }

        int idx = rand() % emptyCells.size();
        row = emptyCells[idx].first;
        col = emptyCells[idx].second;
    }

    int evaluateBoard(const Board& board) const {
        char opponentSymbol = (symbol == 'X') ? 'O' : 'X';
        if (board.checkWin(symbol)) {
            return 10;
        }
        if (board.checkWin(opponentSymbol)) {
            return -10;
        }
        return 0;
    }

    void getBestMove(Board& board, int& row, int& col) const {
        int bestScore = -1000;
        row = -1;
        col = -1;
        int n = board.getSize();

        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < n; ++c) {
                if (board.isValidMove(r, c)) {
                    Board nextBoard = board;
                    nextBoard.makeMove(r, c, symbol);
                    int score = minimax(nextBoard, false);
                    if (score > bestScore) { // strict '>'
                        bestScore = score;
                        row = r;
                        col = c;
                    }
                }
            }
        }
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
#include <cassert>

int main() {
    srand(static_cast<unsigned int>(time(nullptr)));
    cout << "Running 14 verification tests...\n";

    // Test 1: Board initial state is empty & not full
    {
        Board b(3);
        assert(b.getSize() == 3);
        assert(!b.isFull());
        assert(b.isValidMove(0, 0));
        cout << "[PASS] Test 1: Board initialization\n";
    }

    // Test 2: Board makeMove & invalid/occupied move
    {
        Board b(3);
        assert(b.makeMove(1, 1, 'X'));
        assert(!b.isValidMove(1, 1));
        assert(!b.makeMove(1, 1, 'O'));
        assert(!b.isValidMove(-1, 0));
        assert(!b.isValidMove(3, 3));
        cout << "[PASS] Test 2: Move validation & bounds\n";
    }

    // Test 3: Board getCell out of range
    {
        Board b(3);
        b.makeMove(0, 2, 'O');
        assert(b.getCell(0, 2) == 'O');
        assert(b.getCell(5, 5) == ' ');
        cout << "[PASS] Test 3: Board getCell\n";
    }

    // Test 4: Win detection (Row)
    {
        Board b(3);
        b.makeMove(0, 0, 'X');
        b.makeMove(0, 1, 'X');
        b.makeMove(0, 2, 'X');
        assert(b.checkWin('X'));
        assert(!b.checkWin('O'));
        cout << "[PASS] Test 4: Row win detection\n";
    }

    // Test 5: Win detection (Column)
    {
        Board b(3);
        b.makeMove(0, 1, 'O');
        b.makeMove(1, 1, 'O');
        b.makeMove(2, 1, 'O');
        assert(b.checkWin('O'));
        cout << "[PASS] Test 5: Column win detection\n";
    }

    // Test 6: Win detection (Diagonals)
    {
        Board b(3);
        b.makeMove(0, 0, 'X');
        b.makeMove(1, 1, 'X');
        b.makeMove(2, 2, 'X');
        assert(b.checkWin('X'));
        b.reset();
        b.makeMove(0, 2, 'O');
        b.makeMove(1, 1, 'O');
        b.makeMove(2, 0, 'O');
        assert(b.checkWin('O'));
        cout << "[PASS] Test 6: Diagonal win detection\n";
    }

    // Test 7: Full board & draw detection
    {
        Board b(3);
        char moves[3][3] = {
            {'X', 'O', 'X'},
            {'X', 'O', 'O'},
            {'O', 'X', 'X'}
        };
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                b.makeMove(r, c, moves[r][c]);
        assert(b.isFull());
        assert(!b.checkWin('X') && !b.checkWin('O'));
        cout << "[PASS] Test 7: Full board & draw\n";
    }

    // Test 8: Board reset
    {
        Board b(3);
        b.makeMove(0, 0, 'X');
        b.reset();
        assert(b.getCell(0, 0) == ' ');
        assert(!b.isFull());
        cout << "[PASS] Test 8: Board reset\n";
    }

    // Test 9: AIPlayer getDifficulty & setDifficulty
    {
        AIPlayer ai("Bot", 'O', EASY);
        assert(ai.getDifficulty() == EASY);
        ai.setDifficulty(HARD);
        assert(ai.getDifficulty() == HARD);
        cout << "[PASS] Test 9: AIPlayer difficulty getter/setter\n";
    }

    // Test 10: AIPlayer getRandomMove on non-full board
    {
        Board b(3);
        AIPlayer ai("Bot", 'O', EASY);
        int r = -1, c = -1;
        ai.getRandomMove(b, r, c);
        assert(r >= 0 && r < 3 && c >= 0 && c < 3);
        assert(b.isValidMove(r, c));
        cout << "[PASS] Test 10: AI getRandomMove valid cell\n";
    }

    // Test 11: AIPlayer getRandomMove on full board returns (-1, -1)
    {
        Board b(3);
        for (int r = 0; r < 3; ++r)
            for (int c = 0; c < 3; ++c)
                b.makeMove(r, c, 'X');
        AIPlayer ai("Bot", 'O', EASY);
        int r = 0, c = 0;
        ai.getRandomMove(b, r, c);
        assert(r == -1 && c == -1);
        cout << "[PASS] Test 11: AI getRandomMove full board\n";
    }

    // Test 12: AIPlayer evaluateBoard (+10, -10, 0)
    {
        Board b(3);
        AIPlayer ai("Bot", 'O', HARD);
        assert(ai.evaluateBoard(b) == 0);
        b.makeMove(0, 0, 'O');
        b.makeMove(0, 1, 'O');
        b.makeMove(0, 2, 'O');
        assert(ai.evaluateBoard(b) == 10);
        b.reset();
        b.makeMove(1, 0, 'X');
        b.makeMove(1, 1, 'X');
        b.makeMove(1, 2, 'X');
        assert(ai.evaluateBoard(b) == -10);
        cout << "[PASS] Test 12: AI evaluateBoard\n";
    }

    // Test 13: AIPlayer getBestMove takes immediate win
    {
        Board b(3);
        b.makeMove(0, 0, 'O');
        b.makeMove(0, 1, 'O');
        b.makeMove(1, 0, 'X');
        b.makeMove(1, 1, 'X');
        AIPlayer ai("Bot", 'O', HARD);
        int r = -1, c = -1;
        ai.getBestMove(b, r, c);
        assert(r == 0 && c == 2);
        cout << "[PASS] Test 13: AI getBestMove wins\n";
    }

    // Test 14: AIPlayer getBestMove blocks opponent win
    {
        Board b(3);
        b.makeMove(0, 0, 'X');
        b.makeMove(0, 1, 'X');
        b.makeMove(2, 2, 'O');
        AIPlayer ai("Bot", 'O', HARD);
        int r = -1, c = -1;
        ai.getBestMove(b, r, c);
        assert(r == 0 && c == 2);
        cout << "[PASS] Test 14: AI getBestMove blocks\n";
    }

    cout << "All 14 tests passed successfully!\n";
    return 0;
}
#else
int main() {
    Game game;
    game.start();
    return 0;
}
#endif
