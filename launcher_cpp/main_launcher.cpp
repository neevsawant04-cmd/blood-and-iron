#define UNICODE
#define _UNICODE
#include <windows.h>
#include <filesystem>
#include <string>
int WINAPI wWinMain(HINSTANCE,HINSTANCE,PWSTR,int){wchar_t path[MAX_PATH];GetModuleFileNameW(nullptr,path,MAX_PATH);std::filesystem::path root(path);root=root.parent_path();auto game=root/L"BloodAndIron.exe";if(!std::filesystem::exists(game)){MessageBoxW(nullptr,L"Blood & Iron game files are missing. Repair or reinstall the game.",L"Blood & Iron",MB_ICONERROR);return 1;}STARTUPINFOW si{sizeof(si)};PROCESS_INFORMATION pi{};std::wstring command=L"\""+game.wstring()+L"\"";if(!CreateProcessW(game.c_str(),command.data(),nullptr,nullptr,FALSE,0,nullptr,root.c_str(),&si,&pi)){MessageBoxW(nullptr,L"The game could not be started.",L"Blood & Iron",MB_ICONERROR);return 2;}CloseHandle(pi.hThread);CloseHandle(pi.hProcess);return 0;}
