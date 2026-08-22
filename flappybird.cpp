#include <iostream>
#include <conio.h>
#include <windows.h>
#include <fstream>
#include <string>
#include <ctime>

using namespace std;

#define WIN_WIDTH 70
#define SCREEN_WIDTH 90
#define SCREEN_HEIGHT 26
#define GAP_SIZE 7

#define BLACK 0
#define BLUE 1
#define GREEN 2
#define CYAN 3
#define RED 4
#define MAGENTA 5
#define YELLOW 6
#define WHITE 7
#define BRIGHT_BLUE 9
#define BRIGHT_GREEN 10
#define BRIGHT_CYAN 11
#define BRIGHT_RED 12
#define BRIGHT_MAGENTA 13
#define BRIGHT_YELLOW 14
#define BRIGHT_WHITE 15

void setColor(int color)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

class UserManager
{
public:
    void saveScore(string name, int score)
    {
        ifstream fin("users.txt");
        ofstream fout("temp.txt");

        string uname;
        int oldScore;
        bool found = false;

        while (fin >> uname >> oldScore)
        {
            if (uname == name)
            {
                if (score > oldScore)
                    oldScore = score;
                found = true;
            }
            fout << uname << " " << oldScore << endl;
        }

        if (!found)
            fout << name << " " << score << endl;

        fin.close();
        fout.close();
        remove("users.txt");
        rename("temp.txt", "users.txt");
    }

    void showLeaderboard()
    {
        system("cls");
        ifstream fin("users.txt");

        string name[100];
        int score[100];
        int count = 0;

        while (fin >> name[count] >> score[count])
            count++;
        fin.close();

        for (int i = 0; i < count - 1; i++)
            for (int j = i + 1; j < count; j++)
                if (score[j] > score[i])
                {
                    swap(score[i], score[j]);
                    swap(name[i], name[j]);
                }

        setColor(BRIGHT_MAGENTA);
        cout << endl
            << endl;
        cout << " ------------------------------------------------------------------------------------------------------------ " << endl;
        cout << "|  ##       ######    ######    #####     ######    #####     #####     ######    #####     #####    #####   |" << endl;
        cout << "|  ##       ##        ##   ##   ##  ##    ##        ##  ##    ##  ##   ##      ##  ##  ##    ##  ##   ##  ##  |" << endl;
        cout << "|  ##       ####      ######    ##   ##   ####      #####     #####    ##      ##  #####     #####    ##   ## |" << endl;
        cout << "|  ##       ##        ##   ##   ##  ##    ##        ##  ##    ##  ##   ##      ##  ##  ##    ##  ##   ##  ##  |" << endl;
        cout << "|  ######   ######    ##   ##   #####     ######    ##   ##   #####      ######    ##   ##   ##   ##  #####   |" << endl;
        cout << " ------------------------------------------------------------------------------------------------------------ " << endl;
        cout << endl
            << endl;

        setColor(WHITE);
        cout << "\t--------------------------------\n";
        setColor(BRIGHT_CYAN);
        cout << "\t|   NAME           |   SCORE   |\n";
        cout << "\t--------------------------------\n";

        setColor(BRIGHT_YELLOW);
        for (int i = 0; i < count; i++)
        {
            cout << "\t| ";
            cout.width(15);
            cout << left << name[i];
            cout << " | ";
            cout.width(7);
            cout << score[i];
            cout << " |\n";
        }

        setColor(WHITE);
        cout << "\t--------------------------------\n";
        cout << "\nPress any key...";
        _getch();
    }
};

class FlappyBirdGame
{
private:
    HANDLE console;
    COORD CursorPosition;

    int pipePos[2], gapPos[2], pipeFlag[2];
    int birdPos, score;
    string username;
    int sleepTime;

    UserManager user;

    char bird[2][6] = {
        {'/', '-', '-', 'o', '\\', ' '},
        {'|', '_', '_', '_', ' ', '>'} };

public:
    FlappyBirdGame()
    {
        console = GetStdHandle(STD_OUTPUT_HANDLE);
        srand((unsigned)time(NULL));
    }

    void chooseDifficulty()
    {
        system("cls");
        setColor(BRIGHT_CYAN);
        cout << "Select Difficulty:\n\n";
        setColor(BRIGHT_YELLOW);
        cout << "1. Easy\n";
        cout << "2. Medium\n";
        cout << "3. Hard\n\n";
        setColor(WHITE);
        cout << "Enter choice: ";

        char ch = _getche();
        switch (ch)
        {
        case '1':
            sleepTime = 120;
            break;
        case '2':
            sleepTime = 100;
            break;
        case '3':
            sleepTime = 70;
            break;
        default:
            sleepTime = 100;
            break;
        }
    }

    void gotoxy(int x, int y)
    {
        CursorPosition.X = x;
        CursorPosition.Y = y;
        SetConsoleCursorPosition(console, CursorPosition);
    }

    void setCursor(bool visible)
    {
        CONSOLE_CURSOR_INFO info;
        info.bVisible = visible;
        info.dwSize = 20;
        SetConsoleCursorInfo(console, &info);
    }

    void drawBorder()
    {
        setColor(BRIGHT_CYAN);
        for (int i = 0; i <= SCREEN_WIDTH; i++)
        {
            gotoxy(i, 0);
            cout << "=";
            gotoxy(i, SCREEN_HEIGHT);
            cout << "=";
        }
        for (int i = 0; i <= SCREEN_HEIGHT; i++)
        {
            gotoxy(0, i);
            cout << "|";
            gotoxy(SCREEN_WIDTH, i);
            cout << "|";
            gotoxy(WIN_WIDTH, i);
            cout << "|";
        }
        setColor(WHITE);
    }

    void genPipe(int i)
    {
        gapPos[i] = 3 + rand() % 14;
    }

    void drawBird()
    {
        setColor(BRIGHT_YELLOW);
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 6; j++)
            {
                gotoxy(j + 2, i + birdPos);
                cout << bird[i][j];
            }
        setColor(WHITE);
    }

    void eraseBird()
    {
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 6; j++)
            {
                gotoxy(j + 2, i + birdPos);
                cout << " ";
            }
    }

    void drawPipe(int i)
    {
        if (pipeFlag[i])
        {
            setColor(BRIGHT_GREEN);
            for (int j = 0; j < gapPos[i]; j++)
            {
                gotoxy(WIN_WIDTH - pipePos[i], j + 1);
                cout << char(219) << char(219) << char(219);
            }
            for (int j = gapPos[i] + GAP_SIZE; j < SCREEN_HEIGHT - 1; j++)
            {
                gotoxy(WIN_WIDTH - pipePos[i], j + 1);
                cout << char(219) << char(219) << char(219);
            }
            setColor(WHITE);
        }
    }

    void erasePipe(int i)
    {
        if (pipeFlag[i])
        {
            for (int j = 0; j < SCREEN_HEIGHT; j++)
            {
                gotoxy(WIN_WIDTH - pipePos[i], j);
                cout << "   ";
            }
        }
    }

    void updateScore()
    {
        setColor(BRIGHT_WHITE);
        gotoxy(WIN_WIDTH + 3, 3);
        cout << "==========";
        gotoxy(WIN_WIDTH + 3, 4);
        cout << " SCORE ";
        gotoxy(WIN_WIDTH + 3, 5);
        cout << "  " << score;
        gotoxy(WIN_WIDTH + 3, 6);
        cout << "==========";
        setColor(WHITE);
    }

    int collision()
    {
        if (pipePos[0] >= 56 && pipePos[0] <= 58)
        {
            if (birdPos < gapPos[0] || birdPos > gapPos[0] + GAP_SIZE)
                return 1;
        }
        return 0;
    }
    void victory()
    {
        system("cls");

        Beep(800, 300);
        Beep(1000, 300);

        setColor(BRIGHT_GREEN);
        cout << endl << endl;
        cout << " ----------------------------------------------------------------------------------------------------------- " << endl;
        cout << "|  ####   ####  ##  ##   ####  ####    ###  #####  ##  ##  ##       ###  #####  ##   ####  ##  ##   ####  |" << endl;
        cout << "| ##     ##  ## ### ##  ##     ## ##  ## ##   #    ##  ##  ##      ## ##   #    ##  ##  ## ### ##  ##     |" << endl;
        cout << "| ##     ##  ## ######  ## ### ####   #####   #    ##  ##  ##      #####   #    ##  ##  ## ######   ####  |" << endl;
        cout << "| ##     ##  ## ## ###  ##  ## ## ##  ## ##   #    ##  ##  ##      ## ##   #    ##  ##  ## ## ###      ## |" << endl;
        cout << "|  ####   ####  ##  ##   ####  ## ##  ## ##   #     ####   ######  ## ##   #    ##   ####  ##  ##   ####  |" << endl;
        cout << " ----------------------------------------------------------------------------------------------------------- " << endl;

        setColor(BRIGHT_YELLOW);
        cout << "\tCongratulations, " << username << "! You have beaten the game!\n";
        cout << "\tFinal Score: " << score << endl << endl;

        setColor(WHITE);
        user.saveScore(username, score);
        cout << "\nPress any key to return to menu...";
        _getch();
    }


    void gameOver()
    {
        Beep(1000, 500);
        system("cls");
        setColor(BRIGHT_RED);
        cout << "" << endl
            << endl;
        cout << " ------------------------------------------------------------------------- " << endl;
        cout << "|    #####      #     #       # ######       ####  #       ###### ####    |" << endl;
        cout << "|   #          # #    # #   # # #           #    #  #     # #     #   #   |" << endl;
        cout << "|   #  ####   #   #   #  # #  # #####       #    #   #   #  ####  ####    |" << endl;
        cout << "|   #  #  #  #######  #   #   # #           #    #    # #   #     # #     |" << endl;
        cout << "|    #####  #       # #       # ######       ####      #    ##### #   #   |" << endl;
        cout << " ------------------------------------------------------------------------- " << endl;
        cout << "" << endl
            << endl;
        setColor(BRIGHT_YELLOW);
        cout << "\tScore: " << score << endl;
        setColor(WHITE);

        user.saveScore(username, score);
        cout << "\nPress any key...";
        _getch();
    }

    void play()
    {
        system("cls");
        cout << "Enter username: ";
        cin >> username;

        chooseDifficulty();

        birdPos = 6;
        score = 0;

        pipeFlag[0] = 1;
        pipeFlag[1] = 0;

        pipePos[0] = 4;
        pipePos[1] = 4;

        genPipe(0);
        genPipe(1);

        system("cls");
        drawBorder();
        updateScore();

        gotoxy(20, 10);
        cout << "Press any key to start...";
        _getch();

        while (true)
        {
            if (_kbhit())
            {
                char ch = _getch();
                if (ch == 32 && birdPos > 3)
                    birdPos -= 3;
                Beep(1500, 5);
                if (ch == 27)
                    break;
            }

            drawBird();
            drawPipe(0);
            drawPipe(1);

            if (collision())
            {
                gameOver();
                break;
            }

            Sleep(sleepTime);

            if (score >= 100)
            {
                victory();
                break;
            }


            eraseBird();
            erasePipe(0);
            erasePipe(1);

            birdPos++;

            if (pipeFlag[0])
                pipePos[0] += 2;
            if (pipeFlag[1])
                pipePos[1] += 2;

            if (pipePos[0] >= 40 && pipePos[0] < 42)
            {
                pipeFlag[1] = 1;
                pipePos[1] = 4;
                genPipe(1);
            }

            if (pipePos[0] > 68)
            {
                score++;
                updateScore();
                pipeFlag[1] = 0;
                pipePos[0] = pipePos[1];
                gapPos[0] = gapPos[1];
            }

            if (birdPos > SCREEN_HEIGHT - 2)
            {
                gameOver();
                break;
            }
        }
    }

    void instructions()
    {
        system("cls");
        setColor(BRIGHT_CYAN);
        cout << "INSTRUCTIONS\n\n";
        setColor(WHITE);
        cout << "SPACE : Jump\nESC   : Exit\n";
        cout << "\nPress any key...";
        _getch();
    }

    void menu()
    {
        setCursor(false);
        while (true)
        {
            system("cls");

            setColor(BRIGHT_CYAN);
            cout << "" << endl;
            cout << " --------------------------------------------------------  " << endl;
            cout << "|                                                        | " << endl;
            cout << "|   #### #    #### #### #### #   #    ###  # ###  ###    | " << endl;
            cout << "|   #    #    #  # #  # #  # #   #    #  # # #  # #  #   | " << endl;
            cout << "|   ###  #    #### #### #### #####    ###  # ###  #  #   | " << endl;
            cout << "|   #    #    #  # #    #      #      #  # # #  # #  #   | " << endl;
            cout << "|   #    #### #  # #    #      #      ###  # #  # ###    | " << endl;
            cout << "|                                                        | " << endl;
            cout << " --------------------------------------------------------  " << endl;
            cout << "" << endl
                << endl;

            setColor(BRIGHT_YELLOW);
            cout << "1. Start Game\n";
            cout << "2. Instructions\n";
            cout << "3. Leaderboard\n";
            cout << "4. Exit\n";

            setColor(WHITE);
            cout << "\nEnter choice: ";

            char ch = _getche();
            if (ch == '1')
                play();
            else if (ch == '2')
                instructions();
            else if (ch == '3')
                user.showLeaderboard();
            else if (ch == '4')
                exit(0);
        }
    }
};

int main()
{
    FlappyBirdGame game;
    game.menu();
    return 0;
}
