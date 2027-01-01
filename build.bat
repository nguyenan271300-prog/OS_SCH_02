@echo off
g++ -std=c++17 -O2 source/sjf.cpp source/srtf.cpp source/metrics.cpp source/csv_io.cpp source/test.cpp -o test.exe || exit /b 1
test.exe || exit /b 1
g++ -std=c++17 -O2 source/sjf.cpp source/srtf.cpp source/metrics.cpp source/csv_io.cpp source/main.cpp -o app.exe -mwindows -static -lcomdlg32 -lgdi32 || exit /b 1
start app.exe
