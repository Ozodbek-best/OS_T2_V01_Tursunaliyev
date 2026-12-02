# OS_T2_V01_Tursunaliyev — 2-topshiriq, 1-variant
gcc -Wall -Wextra -g -o main main.c
./main
valgrind --leak-check=full --log-file=valgrind.txt ./main < test1.txt
