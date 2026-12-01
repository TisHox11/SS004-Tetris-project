#include <iostream>
#include <conio.h>
#include <ctime>
#include <windows.h>
#include <fstream>

using namespace std;
#define H 20
#define W 15
char board[H][W] = {};

int x, y, b;
int nextB;           // Luu chi so khoi gach tiep theo
int score = 0;       // Diem so hien tai cua nguoi choi
int level = 1;       // Cap do hien tai
int dropSpeed = 500; // Toc do roi (ms), giam dan khi len cap
int ghostY = 0;         // Toa do y du kien cham day cua khoi gach
bool showGhost = false; // Bat/tat ve bong gach
int highScore = 0;        // Ky luc diem cao nhat
bool isNewRecord = false; // Danh dau van choi vua pha ky luc

char blocks[28][4][4] = {
    // --- GOC 0 DO (0 -> 6) ---
    {{' ',' ',' ',' '}, {'I','I','I','I'}, {' ',' ',' ',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ','T',' ',' '}, {'T','T','T',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ','S','S',' '}, {'S','S',' ',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'Z','Z',' ',' '}, {' ','Z','Z',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'J',' ',' ',' '}, {'J','J','J',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ',' ','L',' '}, {'L','L','L',' '}, {' ',' ',' ',' '}},

    // --- GOC 90 DO (7 -> 13) ---
    {{' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}},
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}},
    {{' ','T',' ',' '}, {' ','T','T',' '}, {' ','T',' ',' '}, {' ',' ',' ',' '}},
    {{' ','S',' ',' '}, {' ','S','S',' '}, {' ',' ','S',' '}, {' ',' ',' ',' '}},
    {{' ',' ','Z',' '}, {' ','Z','Z',' '}, {' ','Z',' ',' '}, {' ',' ',' ',' '}},
    {{' ','J','J',' '}, {' ','J',' ',' '}, {' ','J',' ',' '}, {' ',' ',' ',' '}},
    {{' ','L',' ',' '}, {' ','L',' ',' '}, {' ','L','L',' '}, {' ',' ',' ',' '}},

    // --- GOC 180 DO (14 -> 20) ---
    {{' ',' ',' ',' '}, {'I','I','I','I'}, {' ',' ',' ',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'T','T','T',' '}, {' ','T',' ',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {' ','S','S',' '}, {'S','S',' ',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'Z','Z',' ',' '}, {' ','Z','Z',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'J','J','J',' '}, {' ',' ','J',' '}, {' ',' ',' ',' '}},
    {{' ',' ',' ',' '}, {'L','L','L',' '}, {'L',' ',' ',' '}, {' ',' ',' ',' '}},

    // --- GOC 270 DO (21 -> 27) ---
    {{' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}, {' ','I',' ',' '}},
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}},
    {{' ','T',' ',' '}, {'T','T',' ',' '}, {' ','T',' ',' '}, {' ',' ',' ',' '}},
    {{' ','S',' ',' '}, {' ','S','S',' '}, {' ',' ','S',' '}, {' ',' ',' ',' '}},
    {{' ',' ','Z',' '}, {' ','Z','Z',' '}, {' ','Z',' ',' '}, {' ',' ',' ',' '}},
    {{' ','J',' ',' '}, {' ','J',' ',' '}, {'J','J',' ',' '}, {' ',' ',' ',' '}},
    {{'L','L',' ',' '}, {' ','L',' ',' '}, {' ','L',' ',' '}, {' ',' ',' ',' '}}
};

bool canMove(int dx, int dy); // Kiem tra khoi gach co di chuyen duoc theo (dx, dy)
void block2Board(); // Ghi khoi gach hien tai vao mang board
void boardDelBlock(); // Xoa khoi gach hien tai khoi mang board
void initBoard(); // Khoi tao khung tuong bao quanh bang board
void draw(); // Ve bang game ra man hinh console
void removeLine(); // Kiem tra va xoa cac hang da duoc lap day
void gotoXY(int posX, int posY); // Dua con tro man hinh den toa do (posX,posY)
void hideCursor(); // An con tro nhap nhay tren man hinh console
void initGame(); // Khoi tao thong so ban dau cua van choi
void spawnBlock(); // Sinh khoi gach moi tai dinh man hinh
bool canRotate(int newBlockIndex, int offsetX = 0); // Kiem tra khoi gach co xoay sang trang thai moi duoc khong
void rotateBlock(); // Thuc hien xoay khoi gach khi nhan phim
void hardDrop(); // Ha khoi gach roi cham day ngay lap tuc
void handleInput(bool &isRunning); // Xu ly toan bo su kien nhan phim tu nguoi choi
void updateScoreAndLevel(int linesCount); // Cap nhat diem so, cap do va toc do roi
bool isGameOver(); // Kiem tra dieu kien ket thuc game (thua cuoc)
void drawUI(); // Ve giao dien diem so, khoi tiep theo ben canh bang
void pauseGame(); // Tam dung tro choi khi nhan phim Pause
void showMenu(); // Hien thi man hinh Menu bat dau game
void setColor(int color);          // Doi mau chu tren man hinh Console
int getBlockColor(char blockChar); // Lay ma mau tuong ung voi ky tu khoi gach
int getGhostY();
void loadHighScore(); // Doc diem cao nhat tu file highscore.txt
void saveHighScore(); // Luu diem cao nhat vao file highscore.txt
bool showGameOver(); // Hien thi man hinh ket thuc, tra ve true neu choi lai

int main()
{
// Chuc nang: Khoi tao bo sinh so ngau nhien, hien thi menu, thiet lap van choi va
// dieu phoi vong lap chinh cua game (xu ly phim, roi gach, kiem tra va cham, ve man hinh).
    srand(time(0));
    showMenu();

    bool playAgain = true;
    while (playAgain) {
        playAgain = false;
        initGame();
        spawnBlock();

        bool isRunning = true;
        int elapsed = 0;
        const int frameDelay = 30; // Chu ky quet phim 30ms

        ghostY = getGhostY();
        showGhost = true;
        block2Board();
        draw();
        drawUI();

        while (isRunning) {
            bool needRedraw = false;

            if (kbhit()) {
                boardDelBlock();
                handleInput(isRunning);
                if (!isRunning) break;
                ghostY = getGhostY();
                showGhost = true;
                block2Board();
                needRedraw = true;
            }

            elapsed += frameDelay;
            if (elapsed >= dropSpeed) {
                elapsed = 0;
                boardDelBlock();
                if (canMove(0, 1)) {
                    y++;
                } else {
                    showGhost = false;
                    block2Board();
                    removeLine();
                    spawnBlock();
                    if (isGameOver()) {
                        playAgain = showGameOver();
                        break;
                    }
                }
                ghostY = getGhostY();
                showGhost = true;
                block2Board();
                needRedraw = true;
            }

            if (needRedraw) {
                draw();
                drawUI();
            }
            Sleep(frameDelay);
        }
    }
    return 0;
}

bool canMove(int dx, int dy){
// Chuc nang: Kiem tra xem khi dich chuyen khoi gach hien tai theo do lech (dx, dy)
// thi cac o gach co bi vuot ra khoi khung tuong hoac cham vao gach cu tren board hay khong.
// Su dung de: Xac nhan tinh hop le truoc khi cho khoi gach di chuyen trai, phai, roi xuong
// hoac kiem tra dieu kien thua cuoc trong isGameOver().
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;
                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}
void block2Board(){
// Chuc nang: Sao chep cac ky tu khac khoang trang cua khoi gach hien tai (blocks[b])
// vao mang hai chieu board tai toa do (x, y).
// Su dung de: Co dinh cac khoi gach khi cham day hoac cap nhat vi tri moi cua khoi gach
// truoc khi goi ham draw() de hien thi len man hinh.
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = blocks[b][i][j];
}
void boardDelBlock(){
// Chuc nang: Xoa hinh anh khoi gach hien tai tren mang board bang cach ghi de
// ky tu khoang trang (' ') tai cac vi tri tuong ung voi blocks[b].
// Su dung de: Goi o dau moi vong lap truoc khi xu ly di chuyen hoac xoay gach
// nham tranh de lai vet cu va tranh tu va cham voi chinh no.
    for (int i = 0; i < 4; i++ )
        for (int j = 0; j < 4; j++ )
            if (blocks[b][i][j] != ' ')
                board[y+i][x+j] = ' ';
}
void initBoard(){
// Chuc nang: Khoi tao gia tri cho mang board, ve khung tuong bao quanh bang ky tu '#'
// o cac bien ngoai va dien khoang trang (' ') cho khu vuc choi ben trong.
// Su dung de: Goi trong ham initGame() de tao mat bang sach se truoc khi bat dau van choi.
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
            else board[i][j] = ' ';
}
void draw(){  
// Chuc nang: Dua con tro man hinh ve goc tren cung ben trai (0, 0) bang gotoXY()
// va in toan bo mang board ra cua so Console.
// Su dung de: Cap nhat hinh anh bang game sau moi khung hinh hoac khi co hang bi xoa.
    gotoXY(0, 0);
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            char ch = board[i][j];
            if (ch == ' ' && showGhost) {
                int bi = i - ghostY;
                int bj = j - x;
                if (bi >= 0 && bi < 4 && bj >= 0 && bj < 4 && blocks[b][bi][bj] != ' ') {
                    setColor(8);
                    cout << '.';
                    continue;
                }
            }
            setColor(getBlockColor(ch));
            cout << ch;
        }
        cout << endl;
    }
    setColor(7);
}
void removeLine(){
// Chuc nang: Quet tu day len dinh bang board de tim cac hang da duoc lap day gach,
// xoa hang do bang cach don toan bo cac hang phia tren xuong, dem so hang xoa duoc
// va goi updateScoreAndLevel() de tinh diem.
// Su dung de: Goi ngay sau khi khoi gach da cham day va duoc ghi co dinh vao board.
    int i, j;
    int linesCount = 0;
    for (i = H - 2; i > 0; i--) {
        for (j = 1; j < W - 1; j++)
            if (board[i][j] == ' ') break;
        if (j == W - 1) {
            linesCount++;
            for (int ii = i; ii > 1; ii--)
                for (int jj = 1; jj < W - 1; jj++)
                    board[ii][jj] = board[ii - 1][jj];
            for (int jj = 1; jj < W - 1; jj++)
                board[1][jj] = ' ';
            i++;
            draw();
            drawUI();
            Sleep(200);
        }
    }
    if (linesCount > 0) {
        updateScoreAndLevel(linesCount);
    }
}

void gotoXY(int posX, int posY) {
// Chuc nang: Dua con tro van ban tren cua so Console den toa do cot posX, hang posY.
// Su dung de: Ve de khung hinh moi len khung hinh cu ma khong can xoa trang man hinh,
// giup game chay muot va khong bi chop nhay.
    COORD coord;
    coord.X = posX;
    coord.Y = posY;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);}

void hideCursor() {
// Chuc nang: An dau nhay con tro soan thao tren man hinh Console.
// Su dung de: Goi mot lan luc khoi tao game nham tang tinh tham my cho giao dien.
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorInfo);
}

void initGame() {
// Chuc nang: Thiet lap lai toan bo thong so van dau (score = 0, level = 1, dropSpeed = 500),
// dong thoi goi ham initBoard() va hideCursor() de chuan bi mat bang choi.
// Su dung de: Goi truoc khi buoc vao vong lap chinh hoac khi bat dau van moi.
    score = 0;
    level = 1;
    dropSpeed = 500;
    nextB = rand() % 7;
    hideCursor();
    isNewRecord = false;
    loadHighScore();
    initBoard();
    system("cls");
}

void spawnBlock() {
// Chuc nang: Dat lai toa do xuat phat cho khoi gach moi tai dinh man hinh (x = 5, y = 0),
// gan khoi gach hien tai b bang nextB, va sinh ngau nhien chi so moi cho nextB.
// Su dung de: Goi luc moi vao game va goi moi khi khoi gach truoc do da cham day.
    x = 5;
    y = 0;
    b = nextB;
    nextB = rand() % 7;
}

bool canRotate(int newBlockIndex, int offsetX) {
// Chuc nang: Kiem tra xem tai vi tri (x, y) hien tai, neu thay doi hinh dang khoi gach
// sang trang thai xoay moi (newBlockIndex) thi co bi vuot bien hoac cham gach cu khong.
// Su dung de: Lam dieu kien kiem tra an toan ben trong ham rotateBlock().
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (blocks[newBlockIndex][i][j] != ' ') {
                int xt = x + j + offsetX;
                int yt = y + i;
                if (xt < 1 || xt >= W - 1 || yt < 1 || yt >= H - 1) return false;
                if (board[yt][xt] != ' ') return false;
            }
    return true;
}

void rotateBlock() {
// Chuc nang: Xac dinh chi so hinh dang tiep theo cua khoi gach hien tai khi xoay 90 do,
// goi ham canRotate() de kiem tra, neu hop le thi cap nhat bien b sang hinh dang moi.
// Su dung de: Goi khi nguoi choi nhan phim xoay gach (vi du phim 'w').
    int newBlockIndex = (b + 7) % 28;
    int kicks[] = {0, -1, 1, -2, 2}; // Thu xoay tai cho, roi dich trai/phai 1-2 o
    for (int k = 0; k < 5; k++) {
        if (canRotate(newBlockIndex, kicks[k])) {
            x += kicks[k];
            b = newBlockIndex;
            return;
        }
    }
}
void hardDrop() {
// Chuc nang: Su dung vong lap kiem tra canMove(0, 1) lien tuc de tang tung do y
// cho den khi khoi gach cham sat be mat thap nhat co the ngay trong 1 nhip.
// Su dung de: Goi khi nguoi choi nhan phim Space muon ha nhanh khoi gach.
    while (canMove(0, 1)) {
        y++;
    }
}

void handleInput(bool &isRunning) {
// Chuc nang: Doc ky tu phim vua nhan bang getch() va dieu huong xu ly:
// - Phim 'a': Neu canMove(-1, 0) dung thi giam x (sang trai).
// - Phim 'd': Neu canMove(1, 0) dung thi tang x (sang phai).
// - Phim 'x': Neu canMove(0, 1) dung thi tang y (roi nhanh 1 o).
// - Phim 'w': Goi ham rotateBlock() de xoay khoi gach.
// - Phim Space: Goi ham hardDrop() de roi cham day.
// - Phim 'p': Goi ham pauseGame() de tam dung.
// - Phim 'q': Gan isRunning = false de thoat game.
// Su dung de: Tach toan bo thao tac dieu khien cua nguoi choi thanh mot ham doc lap.
    int c = getch();
    if (c == 0 || c == 224) {
        int arrow = getch();
        if (arrow == 75 && canMove(-1, 0)) x--;       // Mui ten Trai
        else if (arrow == 77 && canMove(1, 0)) x++;   // Mui ten Phai
        else if (arrow == 80 && canMove(0, 1)) y++;   // Mui ten Xuong
        else if (arrow == 72) rotateBlock();          // Mui ten Len
        return;
    }
    if ((c == 'a' || c == 'A') && canMove(-1, 0)) x--;
    else if ((c == 'd' || c == 'D') && canMove(1, 0)) x++;
    else if ((c == 'x' || c == 'X') && canMove(0, 1)) y++;
    else if (c == 'w' || c == 'W') rotateBlock();
    else if (c == ' ') hardDrop();
    else if (c == 'p' || c == 'P') pauseGame();
    else if (c == 'q' || c == 'Q') isRunning = false;
 }

void updateScoreAndLevel(int linesCount) {
// Chuc nang: Tinh diem thuong dua tren so hang xoa duoc cung luc (linesCount),
// cong don vao bien score; neu diem vuot moc thi tang level va giam dropSpeed.
// Su dung de: Goi khi nguoi choi xoa duoc hang trong ham removeLine().
    int bonus = 0;
    switch (linesCount) {
        case 1: bonus = 100; break;
        case 2: bonus = 300; break;
        case 3: bonus = 500; break;
        default: bonus = 800; break;
    }
    score += bonus;
    if (score > highScore) {
        highScore = score;
        isNewRecord = true;
        saveHighScore();
    }
    level = 1 + (score / 500);
    dropSpeed = 500 - (level - 1) * 50;
    if (dropSpeed < 100) dropSpeed = 100;
}

bool isGameOver() {
// Chuc nang: Kiem tra ngay tai thoi diem khoi gach moi vua sinh ra o dinh (x = 5, y = 0),
// neu goi canMove(0, 0) tra ve false (gach cu da chat day toi noc) thi bao thua cuoc.
// Su dung de: Kiem tra sau moi lan goi spawnBlock() de quyet dinh dung vong lap game.
    if (!canMove(0, 0)) return true;
    return false;
}

void drawUI() {
// Chuc nang: Su dung gotoXY() de in khung thong tin ben phai bang board, bao gom:
// Diem so hien tai (score), Cap do (level), Hinh anh khoi gach tiep theo (nextB),
// va danh sach cac phim tat huong dan nguoi choi.
// Su dung de: Goi ngay sau ham draw() o cuoi moi vong lap.
    int uiX = W + 4;
    setColor(11);
    gotoXY(uiX, 1);
    cout << "=== TETRIS GAME ===";
    setColor(7);
    gotoXY(uiX, 3);
    cout << "Diem so (Score): " << score << "    ";
    gotoXY(uiX, 4);
    cout << "Cap do  (Level): " << level << "    ";
    gotoXY(uiX, 5);
    cout << "Ky luc  (Best) : " << highScore << "    ";

    gotoXY(uiX, 6);
    cout << "Khoi tiep theo (Next):";
    for (int i = 0; i < 4; i++) {
        gotoXY(uiX + 2, 7 + i);
        setColor(7);
        cout << "[ ";
        for (int j = 0; j < 4; j++) {
            setColor(getBlockColor(blocks[nextB][i][j]));
            cout << blocks[nextB][i][j];
        }
        setColor(7);
        cout << " ]";
    }

    gotoXY(uiX, 12);
    cout << "--- DIEU KHIEN ---";
    gotoXY(uiX, 13);
    cout << "A/D | <- -> : Trai / Phai";
    gotoXY(uiX, 14);
    cout << "W   | ^     : Xoay gach";
    gotoXY(uiX, 15);
    cout << "X   | v     : Roi nhanh 1 o";
    gotoXY(uiX, 16);
    cout << "Space : Roi cham day";
    gotoXY(uiX, 17);
    cout << "P     : Tam dung (Pause)";
    gotoXY(uiX, 18);
    cout << "Q     : Thoat game";
}

void pauseGame() {
// Chuc nang: Hien thi thong bao tam dung tren man hinh va dung lenh cho phim
// cho den khi nguoi choi nhan lai phim 'p' thi tiep tuc vong lap.
// Su dung de: Giup nguoi choi tam nghi giua van dau.
    int uiX = W + 4;
    gotoXY(uiX, 19);
    cout << ">> DANG TAM DUNG (Nhan P de tiep tuc) <<";
    while (true) {
        char c = getch();
        if (c == 'p' || c == 'P') break;
    }
    gotoXY(uiX, 19);
    cout << "                                        ";
}

void showMenu() {
// Chuc nang: Hien thi ten tro choi Tetris, thong tin nhom thuc hien va huong dan co ban,
// cho nguoi choi nhan phim bat ky de bat dau vao van dau.
// Su dung de: Goi dau tien trong ham main() khi vua mo chuong trinh.
    system("cls");
    hideCursor();
    cout << "============================================" << endl;
    cout << "          CHAO MUNG DEN VOI TETRIS          " << endl;
    cout << "   Phat trien dua tren code mau Thay Toan   " << endl;
    cout << "============================================" << endl << endl;
    cout << "HUONG DAN DIEU KHIEN:" << endl;
    cout << "  - Phim A / D (hoac <- / ->) : Di chuyen sang Trai / Phai" << endl;
    cout << "  - Phim W     (hoac ^)       : Xoay khoi gach 90 do" << endl;
    cout << "  - Phim X     (hoac v)       : Ha nhanh khoi gach 1 o" << endl;
    cout << "  - Phim Space : Roi thang xuong day (Hard Drop)" << endl;
    cout << "  - Phim P     : Tam dung tro choi" << endl;
    cout << "  - Phim Q     : Thoat tro choi" << endl << endl;
    cout << "============================================" << endl;
    cout << ">> Nhan phim bat ky de bat dau van choi...  ";
    getch();
    system("cls");
}

bool showGameOver() {
// Chuc nang: Hien thi thong bao KET THUC TRO CHOI, in ra tong diem cuoi cung
// cua nguoi choi va cho nhan phim truoc khi dong chuong trinh.
// Su dung de: Goi khi ham isGameOver() tra ve gia tri true.
    system("cls");
    cout << "============================================" << endl;
    cout << "        KET THUC TRO CHOI (GAME OVER)       " << endl;
    cout << "============================================" << endl << endl;
    cout << "  -> Tong diem dat duoc : " << score << endl;
    cout << "  -> Cap do dat duoc    : " << level << endl;
    cout << "  -> Ky luc cao nhat    : " << highScore << endl;
    if (isNewRecord) {
        cout << "  *** CHUC MUNG! BAN DA PHA KY LUC MOI! ***" << endl;
    }
    cout << endl;
    cout << "============================================" << endl;
    cout << ">> Nhan R de choi lai | Nhan Q de thoat... ";
    while (true) {
        char c = getch();
        if (c == 'r' || c == 'R') return true;
        if (c == 'q' || c == 'Q') return false;
    }
 }

 void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

int getBlockColor(char blockChar) {
    switch (blockChar) {
        case 'I': return 11; // Xanh Cyan
        case 'O': return 14; // Vang
        case 'T': return 13; // Tim
        case 'S': return 10; // Xanh la
        case 'Z': return 12; // Do
        case 'J': return 9;  // Xanh lam
        case 'L': return 6;  // Cam/Nau vang
        case '#': return 8;  // Xam (tuong bao)
        default:  return 7;  // Trang mac dinh
    }
}

int getGhostY() {
    int dy = 0;
    while (canMove(0, dy + 1)) {
        dy++;
    }
    return y + dy;
}

void loadHighScore() {
    ifstream inFile("highscore.txt");
    if (inFile.is_open()) {
        inFile >> highScore;
        inFile.close();
    } else {
        highScore = 0;
    }
}

void saveHighScore() {
    ofstream outFile("highscore.txt");
    if (outFile.is_open()) {
        outFile << highScore;
        outFile.close();
    }
}
