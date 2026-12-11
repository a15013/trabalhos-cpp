
#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>

using namespace std;

const int LARGURA = 50;
const int ALTURA = 22;

int jogadorY, computadorY;
int bolaX, bolaY;
int vx, vy;

int pontosJogador = 0;
int pontosComputador = 0;

bool fim = false;

HANDLE consola = GetStdHandle(STD_OUTPUT_HANDLE);

void posicionarCursor(int x, int y)
{
    COORD pos;
    pos.X = x;
    pos.Y = y;
    SetConsoleCursorPosition(consola, pos);
}

void esconderCursor()
{
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consola, &info);
}


void iniciar()
{
    jogadorY = ALTURA / 2;
    computadorY = ALTURA / 2;

    bolaX = LARGURA / 2;
    bolaY = ALTURA / 2;

    vx = -1;
    vy = 1;
}

void desenhar()
{
    string nomeJogador;
    char mapa[ALTURA][LARGURA];

    cout << "Digite o seu nome: ";
    cin >> nomeJogador;

    for (int y = 0; y < ALTURA; y++)
    {
        for (int x = 0; x < LARGURA; x++)
        {
            mapa[y][x] = ' ';
        }
    }

    // Bordas
    for (int x = 0; x < LARGURA; x++)
    {
        mapa[0][x] = '#';
        mapa[ALTURA - 1][x] = '#';
    }

    // Raquete do jogador
    for (int i = -2; i <= 2; i++)
        mapa[jogadorY + i][1] = '|';

    // Raquete do computador
    for (int i = -2; i <= 2; i++)
        mapa[computadorY + i][LARGURA - 2] = '|';

    // Bola
    mapa[bolaY][bolaX] = 'O';

    posicionarCursor(0, 0);

    cout << "       PONG - JOGADOR VS COMPUTADOR       \n";
    cout << "       " << nomeJogador << " : " << pontosJogador
         << "     COMPUTADOR: " << pontosComputador
         << "          \n";

    for (int y = 0; y < ALTURA; y++)
    {
        for (int x = 0; x < LARGURA; x++)
            cout << mapa[y][x];

        cout << '\n';
    }

    cout << "W = CIMA | S = BAIXO | X = SAIR          ";
    cout.flush();
}

void input()
{
    while (_kbhit())
    {
        char tecla = _getch();

        if (tecla == 'w' || tecla == 'W')
        {
            if (jogadorY > 3)
                jogadorY--;
        }

        if (tecla == 's' || tecla == 'S')
        {
            if (jogadorY < ALTURA - 4)
                jogadorY++;
        }

        if (tecla == 'x' || tecla == 'X')
            fim = true;
    }
}

void logica()
{
    bolaX += vx;
    bolaY += vy;

    // Paredes
    if (bolaY <= 1 || bolaY >= ALTURA - 2)
        vy = -vy;

    // Raquete do jogador
    if (vx < 0 && bolaX == 2 &&
        bolaY >= jogadorY - 2 &&
        bolaY <= jogadorY + 2)
    {
        vx = 1;
    }

    // Raquete do computador
    if (vx > 0 && bolaX == LARGURA - 3 &&
        bolaY >= computadorY - 2 &&
        bolaY <= computadorY + 2)
    {
        vx = -1;
    }

    // Inteligencia artificial
    if (computadorY < bolaY && computadorY < ALTURA - 3)
        computadorY++;

    else if (computadorY > bolaY && computadorY > 2)
        computadorY--;

    // Pontuacao
    if (bolaX <= 0)
    {
        pontosComputador++;
        iniciar();
    }

    if (bolaX >= LARGURA - 1)
    {
        pontosJogador++;
        iniciar();
    }

    if (pontosJogador >= 5 || pontosComputador >= 5)
        fim = true;
}

int main()
{
    SetConsoleTitleA("PONG - Jogador vs Computador");

    esconderCursor();
    iniciar();

    while (!fim)
    {
        input();
        logica();
        desenhar();

        Sleep(45);
    }

    posicionarCursor(0, ALTURA + 4);

    cout << "\nFIM DO JOGO!\n";

    if (pontosJogador >= 5)
        cout << "GANHASTE!\n";
    else
        cout << "O COMPUTADOR GANHOU!\n";

    cout << "Resultado: " << pontosJogador
         << " - " << pontosComputador << endl;

    system("pause");

    return 0;
}
