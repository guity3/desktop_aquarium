// Test stand-in for the Windows desktop. "new" = 24H2 layout, otherwise the older one.
#include <windows.h>
#include <windowsx.h>
#include <initializer_list>
#include <stdio.h>
static bool NEWL=false,GONE=false; static int clicks=0; static HWND A,B,P,D;
LRESULT CALLBACK pr(HWND h,UINT m,WPARAM w,LPARAM l){ wchar_t c[32]; GetClassNameW(h,c,32);
 if(m==WM_PAINT){ PAINTSTRUCT p; HDC d=BeginPaint(h,&p); if(!wcscmp(c,L"SysListView32")){ RECT r={0,0,70,70}; HBRUSH b=CreateSolidBrush(RGB(250,220,60)); FillRect(d,&r,b); TextOutW(d,8,24,L"ICON",4);} else if(!wcscmp(c,L"WorkerW")||!wcscmp(c,L"Progman")){ RECT r; GetClientRect(h,&r); FillRect(d,&r,CreateSolidBrush(RGB(120,40,40))); } EndPaint(h,&p); return 0; }
 if(m==0x052C){ static int rc=1; FILE*f=fopen("clicks.txt","a"); fprintf(f,"052C lParam=%d\n",(int)l); fclose(f); if(NEWL){ HWND ww=FindWindowExW(P,0,L"WorkerW",0); if(l==0&&ww)DestroyWindow(ww); if(l==1&&!FindWindowExW(P,0,L"WorkerW",0))SetTimer(P,7,700,0);} return 0; }
 if(m==WM_TIMER&&w==8){ KillTimer(h,8); HWND q=FindWindowExW(P,0,L"WorkerW",0); if(q)DestroyWindow(q); if(!GONE)SetTimer(P,7,300,0); return 0; }
 if(m==WM_TIMER&&w==7){ KillTimer(h,7); RECT r; GetClientRect(P,&r); HWND q=CreateWindowExW(0,L"WorkerW",L"",WS_CHILD|WS_VISIBLE,0,0,r.right,r.bottom,P,0,GetModuleHandleW(0),0); SetWindowPos(q,D,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE); return 0; }
 if(m==WM_TIMER){ KillTimer(h,w); if(w==2){ HWND q=FindWindowW(L"AquariumMain",0); PostMessageW(q,WM_CLOSE,0,0); return 0; } FILE*f=fopen("clicks.txt","a"); HWND ps[2]={P,B}; for(HWND p:ps)if(p){ wchar_t n[40]; GetClassNameW(p,n,40); fprintf(f,"children of %ls, front to back:",n); for(HWND c=GetWindow(p,GW_CHILD);c;c=GetWindow(c,GW_HWNDNEXT)){ GetClassNameW(c,n,40); RECT r; GetWindowRect(c,&r); fprintf(f," %ls[%ld..%ld]",n,r.left,r.right); } fprintf(f,"\n"); } fclose(f); return 0; }
 if(m==WM_ERASEBKGND)return 1; if(m==WM_LBUTTONDOWN&&!wcscmp(c,L"SysListView32")){ clicks++; FILE*f=fopen("clicks.txt","a"); fprintf(f,"desktop got click at %d,%d ctrl=%d\n",GET_X_LPARAM(l),GET_Y_LPARAM(l),(w&MK_CONTROL)!=0); fclose(f); } return DefWindowProcW(h,m,w,l); }
int WINAPI wWinMain(HINSTANCE h,HINSTANCE,PWSTR cmd,int){ GONE=wcsstr(cmd,L"gone"); bool nw=NEWL=wcsstr(cmd,L"new"); for(auto n:{L"Progman",L"WorkerW",L"SHELLDLL_DefView",L"SysListView32"}){ WNDCLASSW c={}; c.lpfnWndProc=pr;c.hInstance=h;c.lpszClassName=n; c.hCursor=LoadCursor(0,IDC_ARROW); if(!RegisterClassW(&c)&&!wcscmp(n,L"SysListView32")){} }
 int x=GetSystemMetrics(76),y=GetSystemMetrics(77),W=GetSystemMetrics(78),H=GetSystemMetrics(79); auto top=[&](const wchar_t*c,DWORD ex){ return CreateWindowExW(ex|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,c,L"",WS_POPUP|WS_VISIBLE,x,y,W,H,0,0,h,0); };
 P=top(L"Progman",nw?0x00200000:0); HWND par=P; if(!nw){ B=top(L"WorkerW",0); A=top(L"WorkerW",0); par=A; }
 if(nw) CreateWindowExW(0,L"WorkerW",L"",WS_CHILD|WS_VISIBLE,0,0,W,H,P,0,h,0);
 D=CreateWindowExW(WS_EX_LAYERED,L"SHELLDLL_DefView",L"",WS_CHILD|WS_VISIBLE,0,0,W,H,par,0,h,0); SetWindowPos(D,HWND_TOP,0,0,0,0,3); HWND L=CreateWindowExW(0,L"SysListView32",L"",WS_CHILD|WS_VISIBLE,0,0,W,H,D,0,h,0); 
 HRGN r=CreateRectRgn(20,20,90,90); if(wcsstr(cmd,L"region")){SetWindowRgn(nw?D:A,r,TRUE);} SetTimer(P,1,20000,0); if(wcsstr(cmd,L"rebuild"))SetTimer(P,8,11000,0); SetTimer(P,2,400000,0); (void)L;
 MSG m; while(GetMessageW(&m,0,0,0)){TranslateMessage(&m);DispatchMessageW(&m);} }
