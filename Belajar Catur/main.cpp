#include <iostream>
#include <cctype>

// Matriks papan catur dengan inisial bidak
// Huruf kecil = bidak hitam, huruf besar = bidak putih, '.' = kosong
char board[8][8] = {
    { 'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r' },
    { 'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p' },
    { '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.' },
    { '.', '.', '.', '.', '.', '.', '.', '.' },
    { 'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P' },
    { 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R' }
};

/**
 * @brief Menampilkan papan catur ke layar.
 * Baris ditampilkan sebagai huruf (A-H), kolom sebagai angka (0-7).
 */
void printBoard() {
    std::cout << "   0 1 2 3 4 5 6 7\n";
    for (int i = 0; i < 8; ++i) {
        std::cout << static_cast<char>('A' + i) << " ";
        for (int j = 0; j < 8; ++j) {
            std::cout << " " << board[i][j];
        }
        std::cout << std::endl;
    }
}

/**
 * @brief Mengecek apakah bidak di posisi asal milik pemain yang benar.
 * @param fromRow Baris asal
 * @param fromCol Kolom asal
 * @param isWhiteTurn True jika giliran putih, false jika hitam
 * @return True jika bidak milik pemain yang sedang giliran
 */
bool isValidTurn(int fromRow, int fromCol, bool isWhiteTurn) {
    char piece = board[fromRow][fromCol];
    if (piece == '.') return false;
    if (isWhiteTurn && piece >= 'A' && piece <= 'Z') return true;
    if (!isWhiteTurn && piece >= 'a' && piece <= 'z') return true;
    return false;
}

/**
 * @brief Melakukan perpindahan bidak dari posisi asal ke tujuan.
 * Validasi: hanya bidak sendiri, tidak makan bidak sendiri, posisi dalam papan.
 * @param fromRow Baris asal
 * @param fromCol Kolom asal
 * @param toRow Baris tujuan
 * @param toCol Kolom tujuan
 * @param isWhiteTurn True jika giliran putih, false jika hitam
 * @return True jika perpindahan berhasil
 */
bool movePiece(int fromRow, int fromCol, int toRow, int toCol, bool isWhiteTurn) {
    if (!isValidTurn(fromRow, fromCol, isWhiteTurn)) {
        std::cout << "Bidak bukan milik Anda!\n";
        return false;
    }
    if (fromRow < 0 || fromRow > 7 || fromCol < 0 || fromCol > 7 ||
        toRow < 0 || toRow > 7 || toCol < 0 || toCol > 7) {
        std::cout << "Posisi di luar papan!\n";
        return false;
    }
    if (board[fromRow][fromCol] == '.') {
        std::cout << "Tidak ada bidak di posisi asal!\n";
        return false;
    }
    // Tidak boleh makan bidak sendiri
    if (isWhiteTurn && board[toRow][toCol] >= 'A' && board[toRow][toCol] <= 'Z') {
        std::cout << "Tidak boleh makan bidak sendiri!\n";
        return false;
    }
    if (!isWhiteTurn && board[toRow][toCol] >= 'a' && board[toRow][toCol] <= 'z') {
        std::cout << "Tidak boleh makan bidak sendiri!\n";
        return false;
    }
    // Pindahkan bidak
    board[toRow][toCol] = board[fromRow][fromCol];
    board[fromRow][fromCol] = '.';
    return true;
}

/**
 * @brief Mengecek apakah posisi (row, col) diserang oleh bidak lawan.
 * Digunakan untuk mendeteksi check dan checkmate.
 * @param row Baris yang dicek
 * @param col Kolom yang dicek
 * @param byWhite True jika dicek oleh bidak putih, false jika hitam
 * @return True jika posisi diserang
 */
bool isAttacked(int row, int col, bool byWhite) {
    // Cek serangan pion
    int dir = byWhite ? -1 : 1;
    char pawn = byWhite ? 'P' : 'p';
    if (row + dir >= 0 && row + dir < 8) {
        if (col > 0 && board[row + dir][col - 1] == pawn) return true;
        if (col < 7 && board[row + dir][col + 1] == pawn) return true;
    }
    // Cek serangan kuda
    char knight = byWhite ? 'N' : 'n';
    int kx[] = { -2, -1, 1, 2, 2, 1, -1, -2 };
    int ky[] = { 1, 2, 2, 1, -1, -2, -2, -1 };
    for (int i = 0; i < 8; ++i) {
        int nx = row + kx[i], ny = col + ky[i];
        if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8 && board[nx][ny] == knight) return true;
    }
    // Cek serangan raja
    char king = byWhite ? 'K' : 'k';
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int nx = row + dx, ny = col + dy;
            if (nx >= 0 && nx < 8 && ny >= 0 && ny < 8 && board[nx][ny] == king) return true;
        }
    }
    // Cek serangan benteng, menteri, gajah (garis lurus dan diagonal)
    char rook = byWhite ? 'R' : 'r';
    char bishop = byWhite ? 'B' : 'b';
    char queen = byWhite ? 'Q' : 'q';
    // Garis lurus (rook/queen)
    int dirx[] = { -1, 1, 0, 0 };
    int diry[] = { 0, 0, -1, 1 };
    for (int d = 0; d < 4; ++d) {
        int nx = row, ny = col;
        while (true) {
            nx += dirx[d]; ny += diry[d];
            if (nx < 0 || nx > 7 || ny < 0 || ny > 7) break;
            if (board[nx][ny] == rook || board[nx][ny] == queen) return true;
            if (board[nx][ny] != '.') break;
        }
    }
    // Diagonal (bishop/queen)
    int dx[] = { -1, -1, 1, 1 };
    int dy[] = { -1, 1, -1, 1 };
    for (int d = 0; d < 4; ++d) {
        int nx = row, ny = col;
        while (true) {
            nx += dx[d]; ny += dy[d];
            if (nx < 0 || nx > 7 || ny < 0 || ny > 7) break;
            if (board[nx][ny] == bishop || board[nx][ny] == queen) return true;
            if (board[nx][ny] != '.') break;
        }
    }
    return false;
}

/**
 * @brief Mencari posisi raja pada papan.
 * @param white True untuk raja putih, false untuk raja hitam
 * @param row Output baris raja
 * @param col Output kolom raja
 */
void findKing(bool white, int& row, int& col) {
    char king = white ? 'K' : 'k';
    for (int i = 0; i < 8; ++i)
        for (int j = 0; j < 8; ++j)
            if (board[i][j] == king) {
                row = i; col = j;
                return;
            }
}

/**
 * @brief Mengecek apakah raja sedang di-check.
 * @param white True untuk raja putih, false untuk raja hitam
 * @return True jika raja sedang di-check
 */
bool isCheck(bool white) {
    int kr, kc;
    findKing(white, kr, kc);
    return isAttacked(kr, kc, !white);
}

/**
 * @brief Mengecek apakah raja sedang checkmate (tidak bisa lolos dari serangan).
 * @param white True untuk raja putih, false untuk raja hitam
 * @return True jika raja sedang checkmate
 */
bool isCheckmate(bool white) {
    if (!isCheck(white)) return false;
    int kr, kc;
    findKing(white, kr, kc);
    // Cek semua kotak sekitar raja
    for (int dx = -1; dx <= 1; ++dx) {
        for (int dy = -1; dy <= 1; ++dy) {
            if (dx == 0 && dy == 0) continue;
            int nr = kr + dx, nc = kc + dy;
            if (nr < 0 || nr > 7 || nc < 0 || nc > 7) continue;
            // Hanya boleh pindah ke kotak kosong atau kotak lawan
            char target = board[nr][nc];
            if (white && (target == '.' || (target >= 'a' && target <= 'z'))) {
                // Simulasi pindah raja
                char temp = board[nr][nc];
                board[nr][nc] = 'K';
                board[kr][kc] = '.';
                bool safe = !isAttacked(nr, nc, false);
                board[kr][kc] = 'K';
                board[nr][nc] = temp;
                if (safe) return false;
            }
            if (!white && (target == '.' || (target >= 'A' && target <= 'Z'))) {
                char temp = board[nr][nc];
                board[nr][nc] = 'k';
                board[kr][kc] = '.';
                bool safe = !isAttacked(nr, nc, true);
                board[kr][kc] = 'k';
                board[nr][nc] = temp;
                if (safe) return false;
            }
        }
    }
    return true;
}

/**
 * @brief Fungsi utama program. Menjalankan loop permainan catur.
 * Input: baris (huruf) dan kolom (angka) asal dan tujuan.
 * Setelah setiap langkah, dicek apakah lawan dalam kondisi check/checkmate.
 */
int main() {
    bool isWhiteTurn = true;
    while (true) {
        printBoard();
        std::cout << (isWhiteTurn ? "Giliran Putih" : "Giliran Hitam") << std::endl;
        char fr_h, tr_h;
        int fc, tc;
        std::cout << "Masukkan baris (huruf) dan kolom (angka) asal (misal: A 0): ";
        std::cin >> fr_h >> fc;
        std::cout << "Masukkan baris (huruf) dan kolom (angka) tujuan (misal: B 0): ";
        std::cin >> tr_h >> tc;
        int fr = std::toupper(fr_h) - 'A';
        int tr = std::toupper(tr_h) - 'A';
        if (movePiece(fr, fc, tr, tc, isWhiteTurn)) {
            // Setelah langkah, cek check dan checkmate lawan
            bool nextWhite = !isWhiteTurn;
            if (isCheck(nextWhite)) {
                std::cout << "CHECK untuk " << (nextWhite ? "Putih" : "Hitam") << "!\n";
                if (isCheckmate(nextWhite)) {
                    std::cout << "CHECKMATE! " << (isWhiteTurn ? "Putih" : "Hitam") << " menang.\n";
                    break;
                }
            }
            isWhiteTurn = nextWhite;
        }
    }
    return 0;
}