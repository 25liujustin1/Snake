#include <iostream>
#include <thread>
#include <chrono>
#include <conio.h>
#include <atomic>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAXROWS = 24;
const int MAXCOLS = 24;

const int UP = 0;
const int RIGHT = 1;
const int DOWN = 2;
const int LEFT = 3;
const int NUMDIRS = 4;

int highscore = 0;

class arena;
class game;
void delay(int ms);
void clearScreen();
int rng(int min, int max);

class snake {

public:
    snake(arena* ap);
    int m_grid[MAXROWS][MAXCOLS] = {};
    int length() const;
    bool move();
    void dir(char &head, char &tail);
    void hemipeniunivecixy();
    atomic<bool> snak;

private:
    int headR;
    int headC;
    int tailR;
    int tailC;
    int m_length;
    bool growth;
    atomic <int> m_dir;
    arena* m_arena;

};

class arena {

public:
    arena(game* m_game, int rows, int cols);
    ~arena();
    int appleR() const;
    int appleC() const;
    int rows() const;
    int cols() const;
    snake* snek() const;
    void display();
    bool isPosInBounds(int r, int c);
    void appleSpawner();

private:
    int appler;
    int applec;
    int m_rows;
    int m_cols;
    snake* m_snake;
    game* m_game;

};

class game {

public:
    game(int rows, int cols);
    ~game();
    void play();

private:
    arena* m_arena;
    int m_points;

};

snake::snake(arena* ap) {

    m_arena = ap;
    m_length = 3;
    m_dir = 1;
    headR = m_arena->rows() / 2;
    headC = 3;
    tailR = m_arena->rows() / 2;
    tailC = 1;
    growth = false;
    snak = true;

    m_grid[headR][headC] = 1;
    m_grid[m_arena->rows() / 2][2] = 2;
    m_grid[tailR][tailC] = m_length;
}

int snake::length() const{
    return m_length;
}

bool snake::move() {

    if (m_length == m_arena->rows()*m_arena->cols()) {
        return false;
    }

    switch (m_dir) {
    case 0:
        if (!m_arena->isPosInBounds(headR - 1, headC)) {
            return false;
        }
        if (m_grid[headR - 1][headC] != 0) {
            return false;
        }
        headR -= 1;
        break;
    case 1:
        if (!m_arena->isPosInBounds(headR, headC + 1)) {
            return false;
        }
        if (m_grid[headR][headC + 1] != 0) {
            return false;
        }
        headC += 1;
        break;
    case 2:
        if (!m_arena->isPosInBounds(headR + 1, headC)) {
            return false;
        }
        if (m_grid[headR + 1][headC] != 0) {
            return false;
        }
        headR += 1;
        break;
    case 3:
        if (!m_arena->isPosInBounds(headR, headC - 1)) {
            return false;
        }
        if (m_grid[headR][headC - 1] != 0) {
            return false;
        }
        headC -= 1;
        break;
    }

    if (headR == m_arena->appleR() && headC == m_arena->appleC()) {
        m_arena->appleSpawner();
        growth = true;
        m_length++;
    }

    for (int i = 0; i < m_arena->rows(); i++) {
        for (int j = 0; j < m_arena->cols(); j++) {

            if (!growth) {
                if (m_grid[i][j] == m_length - 1) {
                    tailR = i;
                    tailC = j;
                }
                if (m_grid[i][j] == m_length) {
                    m_grid[i][j] = 0;
                }
            }
            if (m_grid[i][j] != 0) {
                m_grid[i][j] += 1;
            }
        }
    }
    m_grid[headR][headC] = 1;
    growth = false;
    return true;
}

void snake::dir(char& head, char& tail) {

    switch (m_dir) {
    case 0:
        head = 'A';
        break;
    case 1:
        head = '>';
        break;
    case 2:
        head = 'V';
        break;
    case 3:
        head = '<';
        break;
    }

    if (m_arena->isPosInBounds(tailR + 1, tailC)) {
        if (m_grid[tailR + 1][tailC] == m_length - 1) {
            tail = 'A';
        }
    }
    if (m_arena->isPosInBounds(tailR, tailC + 1)) {
        if (m_grid[tailR][tailC + 1] == m_length - 1) {
            tail = '<';
        }
    }
    if (m_arena->isPosInBounds(tailR - 1, tailC)) {
        if (m_grid[tailR - 1][tailC] == m_length - 1) {
            tail = 'V';
        }
    }
    if (m_arena->isPosInBounds(tailR, tailC - 1)) {
        if (m_grid[tailR][tailC - 1] == m_length - 1) {
            tail = '>';
        }
    }
}

void snake::hemipeniunivecixy() {

    while (snak) {

        if (_kbhit()) {

            int c = _getch();

            if (c == -32 || c == 224 || c == 0) {
                c = _getch();

                switch (c) {
                case 72:
                    if (m_dir != 2) {
                        m_dir = 0;
                        delay(414);
                    }
                    break;
                case 77:
                    if (m_dir != 3) {
                        m_dir = 1;
                        delay(414);
                    }
                    break;
                case 80:
                    if (m_dir != 0) {
                        m_dir = 2;
                        delay(414);
                    }
                    break;
                case 75:
                    if (m_dir != 1) {
                        m_dir = 3;
                        delay(414);
                    }
                    break;
                }
            }
        }
    }
}

arena::arena(game* m_game, int rows, int cols) {

    m_rows = rows;
    m_cols = cols;
    appler = rows/2;
    applec = cols - 3;
    m_snake = new snake(this);
    this->m_game = m_game;
}

arena::~arena() {
    delete m_snake;
}

int arena::appleR() const {
    return appler;
}

int arena::appleC() const {
    return applec;
}

int arena::rows() const {
    return m_rows;
}

int arena::cols() const {
    return m_cols;
}

snake* arena::snek() const{
    return m_snake;
}

void arena::appleSpawner() {

    int candidateR;
    int candidateC;
    do {
        candidateR = rng(0, m_rows - 1);
        candidateC = rng(0, m_cols - 1);
    } while (m_snake->m_grid[candidateR][candidateC] != 0);

    appler = candidateR;
    applec = candidateC;
}

void arena::display() {

    char head;
    char tail;
    m_snake->dir(head, tail);

    for (int i = 0; i < rows(); i++) {
        for (int j = 0; j < cols(); j++) {
            cout << ' ';
            if (i == appler && j == applec) {
                cout << '@';
            }
            else if (m_snake->m_grid[i][j] == 0) {
                cout << '.';
            }
            else if (m_snake->m_grid[i][j] == 1) {
                cout << head;
            }
            else if (m_snake->m_grid[i][j] == m_snake->length()) {
                cout << tail;
            }
            else {
                cout << '/';
            }
            
        }
        cout << endl;
    }
    cout << "High Score: " << highscore << endl;
}

bool arena::isPosInBounds(int r, int c) {

    return (r >= 0 && r < rows() && c >= 0 && c < cols());
}

game::game(int rows, int cols) {

    m_arena = new arena(this, rows, cols);
    m_points = 0;  
}

game::~game() {
    delete m_arena;
}

void game::play() {
    char c;
    bool alive = true;
    m_arena->display();
    cout << "Press any button to start";
    c = _getch();
    thread t(&snake::hemipeniunivecixy, m_arena->snek());

    while (alive) {

        clearScreen();
        alive = m_arena->snek()->move();
        if (highscore < m_arena->snek()->length() - 3) {
            highscore = m_arena->snek()->length() - 3;
        }
        m_arena->display();
        m_arena->snek()->snak = alive;
        delay(432);
    }
    cout << "You have died." << endl;
    t.join();
}

void delay(int ms) {
	this_thread::sleep_for(chrono::milliseconds(ms));
}

int rng(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int main() {
    srand(time(0));

    for (;;) {
        game g(9, 9);
        g.play();
        delay(750);
        for (;;) {
            cout << "Would you like to play again? (y/n)" << endl;
            char c = _getch();
            if (c == 'n') {
                cout << "See you soon." << endl;
                return 0;
            }
            else if (c == 'y') {
                cout << "Good luck." << endl;
                delay(1000);
                break;
            }
        }
        clearScreen();
    }
}

#ifdef _WIN32

#pragma warning(disable : 4005)  // redefined macro in <windows.h>
#include <windows.h>

void clearScreen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    DWORD dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    COORD upperLeft = { 0, 0 };
    DWORD dwCharsWritten;
    FillConsoleOutputCharacter(hConsole, TCHAR(' '), dwConSize, upperLeft,
        &dwCharsWritten);
    SetConsoleCursorPosition(hConsole, upperLeft);
}

#else  // not _WIN32

#include <iostream>
#include <cstring>
#include <cstdlib>

void clearScreen()  // will just write a newline in an Xcode output window
{
    static const char* term = std::getenv("TERM");
    if (term == nullptr || std::strcmp(term, "dumb") == 0)
        std::cout << std::endl;
    else
    {
        static const char* ESC_SEQ = "\x1B[";  // ANSI Terminal esc seq:  ESC [
        std::cout << ESC_SEQ << "2J" << ESC_SEQ << "H" << std::flush;
    }
}

#endif
