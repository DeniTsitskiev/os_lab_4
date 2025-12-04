Лабораторная работа 4
Тема: "Динамические библиотеки"

Запуск и компиляция test1_static.c :
gcc -shared -fPIC -o libsinintegral.so sin_integral.c -lm

gcc -o test1_static test1_static.c -L. -lsinintegral -lm
export LD_LIBRARY_PATH=.  # Чтобы система нашла библиотеку



gcc -shared -fPIC -o primecounter.so prime_counter.c -lm

gcc -o test2_dinamic test2_dinamic.c -ldl