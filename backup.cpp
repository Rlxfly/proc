#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
#include <limits>
#include <algorithm> // Untuk max dan min

using namespace std;

// Variabel Global
char board[3][3];
const char PLAYER = 'X';
const char BOT = 'O'; // Bot atau Player 2
const char EMPTY = ' ';

// --- FUNGSI UTILITAS & UI ---

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

// Inisialisasi papan dengan SPASI (Kosong)
void resetBoard() {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = EMPTY;
        }
    }
}

// Menampilkan papan permainan yang bersih
void drawBoard() {
    cout << "\n";
    cout << "     |     |     " << endl;
    cout << "  " << board[0][0] << "  |  " << board[0][1] << "  |  " << board[0][2] << endl;
    cout << "_____|_____|_____" << endl;
    cout << "     |     |     " << endl;
    cout << "  " << board[1][0] << "  |  " << board[1][1] << "  |  " << board[1][2] << endl;
    cout << "_____|_____|_____" << endl;
    cout << "     |     |     " << endl;
    cout << "  " << board[2][0] << "  |  " << board[2][1] << "  |  " << board[2][2] << endl;
    cout << "     |     |     " << endl;
    cout << "\n";
}

// Cek apakah masih ada kotak kosong
bool isMovesLeft() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == EMPTY)
                return true;
    return false;
}

// Cek status kemenangan
// +10 jika Bot menang, -10 jika Player menang, 0 jika belum ada
int checkWinnerStatus() {
    // Cek Baris
    for (int row = 0; row < 3; row++) {
        if (board[row][0] != EMPTY && board[row][0] == board[row][1] && board[row][1] == board[row][2]) {
            if (board[row][0] == BOT) return +10;
            else if (board[row][0] == PLAYER) return -10;
        }
    }
    // Cek Kolom
    for (int col = 0; col < 3; col++) {
        if (board[0][col] != EMPTY && board[0][col] == board[1][col] && board[1][col] == board[2][col]) {
            if (board[0][col] == BOT) return +10;
            else if (board[0][col] == PLAYER) return -10;
        }
    }
    // Cek Diagonal
    if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
        if (board[0][0] == BOT) return +10;
        else if (board[0][0] == PLAYER) return -10;
    }
    if (board[0][2] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
        if (board[0][2] == BOT) return +10;
        else if (board[0][2] == PLAYER) return -10;
    }
    return 0;
}

bool checkWinGeneric() {
    int score = checkWinnerStatus();
    return (score == 10 || score == -10);
}

// --- LOGIKA BOT (MINIMAX - UNBEATABLE) ---

int minimax(int depth, bool isMax) {
    int score = checkWinnerStatus();

    if (score == 10) return score - depth;
    if (score == -10) return score + depth;
    if (!isMovesLeft()) return 0;

    if (isMax) { // Giliran Bot
        int best = -1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = BOT;
                    best = max(best, minimax(depth + 1, !isMax));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    } else { // Giliran Player
        int best = 1000;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == EMPTY) {
                    board[i][j] = PLAYER;
                    best = min(best, minimax(depth + 1, !isMax));
                    board[i][j] = EMPTY;
                }
            }
        }
        return best;
    }
}

void botMove() {
    int bestVal = -1000;
    int bestMoveRow = -1;
    int bestMoveCol = -1;

    // Jika papan kosong (langkah pertama), ambil tengah atau pojok agar cepat
    // Ini optimasi agar bot tidak loading lama di langkah pertama
    int emptyCount = 0;
    for(int i=0;i<3;i++) for(int j=0;j<3;j++) if(board[i][j] == EMPTY) emptyCount++;
    if(emptyCount == 9 || emptyCount == 8) {
        if(board[1][1] == EMPTY) { board[1][1] = BOT; return; }
        else { board[0][0] = BOT; return; }
    }

    // Minimax
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == EMPTY) {
                board[i][j] = BOT;
                int moveVal = minimax(0, false);
                board[i][j] = EMPTY;

                if (moveVal > bestVal) {
                    bestMoveRow = i;
                    bestMoveCol = j;
                    bestVal = moveVal;
                }
            }
        }
    }
    board[bestMoveRow][bestMoveCol] = BOT;
}

// --- GAMEPLAY ---

void playGame(int mode) {
    resetBoard();
    char currentPlayer = PLAYER;
    bool gameRunning = true;
    int moves = 0;

    while (gameRunning) {
        clearScreen();
        cout << "=== TIC TAC TOE ===" << endl;
        drawBoard();
        if (currentPlayer == PLAYER) {
            int choice;
            cout << "Giliran Player (X)." << endl;
            cout << "Ketik 1-9 (kiri atas s/d kanan bawah): ";
            while (!(cin >> choice) || choice < 1 || choice > 9) {
                cout << "Input salah! Masukkan angka 1-9: ";
                cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            int row = (choice - 1) / 3;
            int col = (choice - 1) % 3;

            if (board[row][col] != EMPTY) {
                cout << "Kotak sudah terisi! Tekan Enter...";
                cin.ignore(); cin.get();
                continue;
            } else {
                board[row][col] = PLAYER;
            }
        } 
        else {
            // Giliran Lawan
            if (mode == 1) { // PvP
                int choice;
                cout << "Giliran Player 2 (O). Ketik 1-9: ";
                while (!(cin >> choice) || choice < 1 || choice > 9) {
                    cout << "Input salah! Masukkan angka 1-9: ";
                    cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                int row = (choice - 1) / 3;
                int col = (choice - 1) % 3;
                if (board[row][col] != EMPTY) {
                     cout << "Kotak sudah terisi! Tekan Enter...";
                     cin.ignore(); cin.get();
                     continue;
                }
                board[row][col] = BOT;
            } 
            else { // Bot
                cout << "Bot sedang berpikir..." << endl;
                botMove();
            }
        }

        moves++;
        // Cek Hasil
        if (checkWinGeneric()) {
            clearScreen();
            drawBoard();
            cout << "HASIL: " << (currentPlayer == PLAYER ? "Player (X) Menang!" : (mode == 1 ? "Player 2 (O) Menang!" : "Bot (O) Menang!")) << endl;
            gameRunning = false;
        } else if (!isMovesLeft()) {
            clearScreen();
            drawBoard();
            cout << "HASIL: SERI (Draw)!" << endl;
            gameRunning = false;
        }

        currentPlayer = (currentPlayer == PLAYER) ? BOT : PLAYER;
    }
}

int main() {
    int mode;
    while (true) {
        clearScreen();
        cout << "=== TIC TAC TOE ===" << endl;
        cout << "1. Player vs Player" << endl;
        cout << "2. Player vs Bot (Hard)" << endl;
        cout << "3. Keluar" << endl;
        cout << "Pilih: ";
        cin >> mode;

        if (mode == 3) break;
        if (mode == 1 || mode == 2) {
            playGame(mode);
            cout << "\nMain lagi? (y/n): ";
            char playAgain;
            cin >> playAgain;
            if (playAgain == 'n' || playAgain == 'N') break;
        }
    }
    return 0;
}
