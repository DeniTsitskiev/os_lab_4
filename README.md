Лабораторная работа 4
Тема: "Динамические библиотеки"

# Сборка первой библиотеки
gcc -shared -fPIC -o libmlb1.so mlb1.c -lm

# Сборка второй библиотеки
gcc -shared -fPIC -o libmlb2.so mlb2.c -lm

# Компиляция программы с ПЕРВОЙ библиотекой
gcc -o main1 main1.c -L. -lmlb1 -lm -Wl,-rpath,.

# Компиляция программы со ВТОРОЙ библиотекой
gcc -o main1 main1.c -L. -lmlb2 -lm -Wl,-rpath,.

# Компиляция второго способа
gcc -o main2 main2.c -ldl
