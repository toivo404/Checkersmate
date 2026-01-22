@echo off
rem Simple build script using cl.exe (run in VS Developer Command Prompt)

set OUTDIR=bin\Debug\x64

if not exist %OUTDIR% (
    mkdir %OUTDIR%
)

cl /EHsc /std:c++17 /I Core /I TicTacToe ^
    /Fe%OUTDIR%\ttt.exe ^
    TicTacToe\main.cpp Core\Core.cpp

cl /EHsc /std:c++17 /I Core /I TicTacToe ^
    /Fe%OUTDIR%\ttt_tests.exe ^
    TicTacToe\TTTTests.cpp Core\Core.cpp

cl /EHsc /std:c++17 /I Core /I TicTacToe ^
    /Fe%OUTDIR%\ttt_mc_tests.exe ^
    TicTacToe\TTT_MC_Tests.cpp Core\Core.cpp

cl /EHsc /std:c++17 /I Core /I TexasHoldEm ^
    /Fe%OUTDIR%\poker.exe ^
    TexasHoldEm\main.cpp Core\Core.cpp

cl /EHsc /std:c++17 /I Core /I TexasHoldEm ^
    /Fe%OUTDIR%\poker_ai_battle.exe ^
    TexasHoldEm\PokerAIBattle.cpp Core\Core.cpp

