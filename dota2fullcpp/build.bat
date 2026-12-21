@echo off
rem Compile versi konsol dan versi website (butuh g++ / MinGW)
g++ -std=c++11 main.cpp fitur.cpp tree.cpp courier.cpp inventory.cpp ui.cpp -o dota2.exe
g++ -std=c++11 web.cpp fitur.cpp tree.cpp courier.cpp inventory.cpp ui.cpp -o dota2-web.exe -lws2_32
echo Selesai.
pause
