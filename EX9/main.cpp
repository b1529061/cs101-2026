#include <iostream>
#include <limits>

using namespace std;

class TicTacToe {
public:
    TicTacToe() {
        ResetBoard();
    }

    void Run() {
        int current_player = 1;
        int moves_count = 0;

        while (true) {
            RenderBoard();

            char mark = (current_player == 1) ? 'X' : 'O';
            int position = ReadMove(current_player);

            int row = (position - 1) / 3;
            int col = (position - 1) % 3;
            board_[row][col] = mark;
            ++moves_count;

            if (HasWon(mark)) {
                RenderBoard();
                cout << "==>Player " << current_player << " win\n";
                break;
            }

            if (moves_count == kBoardSize * kBoardSize) {
                RenderBoard();
                cout << "==>Game draw\n";
                break;
            }

            current_player = (current_player == 1) ? 2 : 1;
        }
    }

private:
    static constexpr int kBoardSize = 3;
    char board_[kBoardSize][kBoardSize]{};

    void ResetBoard() {
        char cell = '1';
        for (int r = 0; r < kBoardSize; ++r) {
            for (int c = 0; c < kBoardSize; ++c) {
                board_[r][c] = cell;
                ++cell;
            }
        }
    }

    int ReadMove(int player) const {
        while (true) {
            cout << "Player " << player << ", 請輸入『1~9』的數字:";
            int choice = 0;
            if (!(cin >> choice)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "輸入無效，請重新輸入『1~9』的數字。\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice < 1 || choice > 9) {
                cout << "範圍錯誤，請重新輸入『1~9』的數字。\n";
                continue;
            }

            int row = (choice - 1) / kBoardSize;
            int col = (choice - 1) % kBoardSize;
            if (board_[row][col] == 'X' || board_[row][col] == 'O') {
                cout << "該位置已被佔用，請重新輸入。\n";
                continue;
            }

            return choice;
        }
    }

    bool HasWon(char mark) const {
        for (int i = 0; i < kBoardSize; ++i) {
            if (board_[i][0] == mark && board_[i][1] == mark && board_[i][2] == mark) {
                return true;
            }
            if (board_[0][i] == mark && board_[1][i] == mark && board_[2][i] == mark) {
                return true;
            }
        }

        if (board_[0][0] == mark && board_[1][1] == mark && board_[2][2] == mark) {
            return true;
        }
        if (board_[0][2] == mark && board_[1][1] == mark && board_[2][0] == mark) {
            return true;
        }

        return false;
    }

    void RenderBoard() const {
        cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";

        for (int r = 0; r < kBoardSize; ++r) {
            // 每一列上方的小方塊分隔列
            cout << "   " << "\xDB" << "   " << "\xDB" << "\n";

            // 中間數字 / X / O 列
            cout << " " << board_[r][0] << " " << "\xDB"
                 << " " << board_[r][1] << " " << "\xDB"
                 << " " << board_[r][2] << "\n";

            // 每一列下方的小方塊分隔列
            cout << "   " << "\xDB" << "   " << "\xDB" << "\n";

            // 列與列之間的橫向分隔條（最後一列下方不畫）
            if (r < kBoardSize - 1) {
                cout << "\xDB\xDB\xDB\xDB\xDB\xDB\xDB\xDB\xDB\xDB\n";
            }
        }
        cout << "\n";
    }
};

int main() {
    TicTacToe game;
    game.Run();
    return 0;
}
