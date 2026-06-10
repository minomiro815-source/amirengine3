#include <windows.h>
#include <commdlg.h>
#include <fstream>
#include <string>
#include <gdiplus.h>

#pragma comment(lib,"comdlg32.lib")
#pragma comment(lib,"gdiplus.lib")

using namespace Gdiplus;


std::string image="";
std::string player="";


bool running=false;

int x=100;
int y=100;
int speed=5;



void OpenFile(
HWND hwnd,
std::string &out)
{

char file[260]={0};

OPENFILENAMEA ofn={};

ofn.lStructSize=sizeof(ofn);
ofn.hwndOwner=hwnd;
ofn.lpstrFile=file;
ofn.nMaxFile=260;

ofn.lpstrFilter=
"Images\0*.png;*.jpg;*.bmp\0";


if(GetOpenFileNameA(&ofn))
{
out=file;
}

}





void LoadGame()
{

std::ifstream in(
"C:\\amir\\game.amir");


std::string line;


while(getline(in,line))
{

if(line.find("player=")==0)
player=line.substr(7);


if(line.find("x=")==0)
x=std::stoi(line.substr(2));


if(line.find("y=")==0)
y=std::stoi(line.substr(2));


if(line.find("speed=")==0)
speed=std::stoi(line.substr(6));

}


in.close();

}





LRESULT CALLBACK Proc(
HWND hwnd,
UINT msg,
WPARAM wParam,
LPARAM lParam)
{


switch(msg)
{


case WM_COMMAND:



if(LOWORD(wParam)==1)
{

OpenFile(hwnd,image);


MessageBoxA(
hwnd,
"Image Added",
"Amir",
MB_OK);

}




if(LOWORD(wParam)==2)
{

OpenFile(hwnd,player);


MessageBoxA(
hwnd,
"Player Added",
"Amir",
MB_OK);

}






if(LOWORD(wParam)==3)
{

CreateDirectoryA(
"C:\\amir",
NULL);



std::ofstream out(
"C:\\amir\\game.amir");



out<<"image="
<<image<<"\n";


out<<"player="
<<player<<"\n";


out<<"x=100\n";
out<<"y=100\n";
out<<"speed=5\n";



out.close();



MessageBoxA(
hwnd,
"Saved game.amir",
"Amir Engine",
MB_OK);

}






if(LOWORD(wParam)==4)
{

LoadGame();

running=true;


SetTimer(
hwnd,
1,
16,
NULL);

}


break;








case WM_TIMER:


if(running)
{


if(GetAsyncKeyState('D')&0x8000)
x+=speed;


if(GetAsyncKeyState('A')&0x8000)
x-=speed;


if(GetAsyncKeyState('W')&0x8000)
y-=speed;


if(GetAsyncKeyState('S')&0x8000)
y+=speed;



InvalidateRect(
hwnd,
NULL,
FALSE);

}


break;







case WM_PAINT:
{

PAINTSTRUCT ps;

HDC hdc=
BeginPaint(
hwnd,
&ps);



FillRect(
hdc,
&ps.rcPaint,
(HBRUSH)GetStockObject(WHITE_BRUSH));




// رسم اللاعب صورة

if(player!="")
{

std::wstring w(
player.begin(),
player.end());


Graphics g(hdc);


Image img(
w.c_str());


g.DrawImage(
&img,
x,
y,
100,
100);

}



EndPaint(
hwnd,
&ps);

}

break;







case WM_DESTROY:

PostQuitMessage(0);

break;


}



return DefWindowProcA(
hwnd,msg,wParam,lParam);

}









int WINAPI WinMain(
HINSTANCE h,
HINSTANCE,
LPSTR,
int)
{


GdiplusStartupInput gd;

ULONG_PTR token;


GdiplusStartup(
&token,
&gd,
NULL);





WNDCLASSA wc={};


wc.lpfnWndProc=Proc;
wc.hInstance=h;
wc.lpszClassName="Amir";


RegisterClassA(&wc);




HWND win=
CreateWindowA(
"Amir",
"Amir 2D Engine",
WS_OVERLAPPEDWINDOW,
100,
100,
900,
600,
0,
0,
h,
0);





CreateWindowA(
"BUTTON",
"Add Image",
WS_VISIBLE|WS_CHILD,
20,
20,
120,
40,
win,
(HMENU)1,
h,
0);




CreateWindowA(
"BUTTON",
"Add Player",
WS_VISIBLE|WS_CHILD,
160,
20,
120,
40,
win,
(HMENU)2,
h,
0);




CreateWindowA(
"BUTTON",
"SAVE",
WS_VISIBLE|WS_CHILD,
300,
20,
120,
40,
win,
(HMENU)3,
h,
0);




CreateWindowA(
"BUTTON",
"RUN",
WS_VISIBLE|WS_CHILD,
440,
20,
120,
40,
win,
(HMENU)4,
h,
0);




ShowWindow(
win,
SW_SHOW);





MSG msg={};


while(GetMessageA(
&msg,
0,
0,
0))
{

TranslateMessage(&msg);
DispatchMessageA(&msg);

}



GdiplusShutdown(token);


return 0;

}