#include <iostream>
#include <windows.h>
#include <conio.h>
#include <stdlib.h>
using namespace std;
using std::string;

void gotoxy(int x, int y){
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
int main(){
    int x, y, i, j;
    int kiri = 7, kanan = 21, bawah = 20; 
    x = 8, y = bawah;
    int lawan[5], xlawan[5], ylawan[5];
    int pelor = 100, xpelor[pelor], ypelor[pelor], dy = 1;
    char key; int start = 0; int lives = 5;
    int poin = 0;
    int k = 1, aktif = 0;
    for ( i = 0; i < 3; i++)
    {
        lawan[i] = 1;
        xlawan[i] = rand()%15;
        if (xlawan[i])
        {
            if (xlawan[i] < kiri)
                xlawan[i] = kiri;
            else if (xlawan[i] > kanan)
                xlawan[i] = kanan;
        }
        ylawan[i] = 0;
    }
    for (i = 0; i < pelor; i++)
    {
        xpelor[i] = x; 
        ypelor[i] = y-1;
    }
    
    while (lives > 0)
    {
        system("cls");
        // gotoxy(1+xpelor,ypelor);
        // cout << " " << xpelor << ", " << ypelor;
        gotoxy(25, 25);
        cout << " " << aktif << " " << k;

        //control
        if (_kbhit())
        {
            key = _getch();
            if (key == 'a'){
                x--;
                if (x < kiri)
                    x = kiri;
                if (start == false){
                    xpelor[aktif]--;
                    if (xpelor[aktif] < kiri)
                        xpelor[aktif] = kiri;
                }
            }
            else if (key == 'd'){
                x++;
                if (x > kanan)
                    x = kanan;
                if (start == false){
                    xpelor[aktif]++;
                    if (xpelor[aktif] < kiri)
                        xpelor[aktif] = kiri;
                }
            }
            else if (key == ' ')
            {
                start = 1;
            }
        }
        
        //print pelor
        gotoxy(xpelor[aktif],ypelor[aktif]);
        cout << ".";

        //inisiasi launch misil
        if (start)
            ypelor[aktif]--;

        if (ypelor[aktif] <= 28)
        {
            gotoxy(x, y-1);
            cout << ".";
            //aktif++;
        }
        
        gotoxy(11,bawah+1);
        cout << "Point: " << poin;
        gotoxy(25, 11);
        cout << "Lives left: " << lives;
        //cetak lawan
        for ( i = 0; i < 3; i++)
        {
            if (lawan[i] >= 1)
            {
                gotoxy(xlawan[i], ylawan[i]-i);
                cout << "O";
            }
        }
        for (i = 0; i < 3; i++){
            ylawan[i]++;    
            //cek kalo kena
            if (((ypelor[aktif]-ylawan[i] == 0 || ypelor[aktif]-ylawan[i] == 1 || ypelor[aktif]-ylawan[i] == -1)&& xpelor[aktif]-xlawan[i] == 0))
            {
                poin++;
                ylawan[i] = 0;
                lawan[i] = 0;
                start = 0;
                xpelor[aktif] = x;
                ypelor[aktif] = y-1;
            }
            if (ylawan[i] >= 1)
            {
                if (ylawan[i] > bawah)
                {
                    ylawan[i] = 0;
                    //lives -= 1;
                }
            }
            if (ypelor[aktif] <= ylawan[3])
            {
                start = 0;
                xpelor[aktif] = x;
                ypelor[aktif] = y-1;
            }
            
        }
        gotoxy(x,y);
        cout << "^";
        for ( i = 0; i < bawah; i++)
        {
            gotoxy(kiri-1, i);
            cout << "|";
            gotoxy(kanan+1, i);
            cout << "|";
        }
        
        for (i=0;i<=12000;i++)
            for (j=0;j<=12000;j++);
    }
    return 0;
}