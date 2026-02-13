#include <iostream>
#include <vector>

using namespace std;

class NQueens {
public:
    NQueens(int n) : N(n) {
        board.resize(N, vector<int>(N, 0));
    }

    void solve() {
        placeQueens(0);
    }

private:
    int N;
    vector<vector<int>> board;

    void printBoard() {
        for (const auto& row : board) {
            for (int cell : row) {
                cout << (cell ? "Q " : ". ");
            }
            cout << endl;
        }
        cout << endl;
    }

    bool isSafe(int row, int col) {
        // Check the same column
        for (int i = 0; i < row; i++)
            if (board[i][col]) return false;

        // Check upper left diagonal
        for (int i = row, j = col; i >= 0 && j >= 0; i--, j--)
            if (board[i][j]) return false;

        // Check upper right diagonal
        for (int i = row, j = col; i >= 0 && j < N; i--, j++)
            if (board[i][j]) return false;

        return true;
    }

    void placeQueens(int row) {
        if (row == N) {
            printBoard();
            return;
        }

        for (int col = 0; col < N; col++) {
            if (isSafe(row, col)) {
                board[row][col] = 1; // Place queen
                placeQueens(row + 1); // Recur to place next queen
                board[row][col] = 0; // Backtrack
            }
        }
    }
};

int main() {
    int N;
    cout << "Enter the number of queens (N): ";
    cin >> N;

    NQueens nQueens(N);
    nQueens.solve();

    return 0;
}