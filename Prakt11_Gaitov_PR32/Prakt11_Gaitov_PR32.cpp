#include <iostream>
#include <fstream>
#include <Windows.h>
#include <conio.h>

using namespace std;

int arena[4];
int arena_count = 4;

struct Robot {
    int energy;
    int score;
    int status;
    int id;
    HANDLE hThreads;
    DWORD idT;
};

int Obstruction(Robot* r) {
    Sleep(3000);
    if (r->energy >= 10) {
        r->energy -= 10;
        r->score += 15;
        return 0;
    }
    return 1;
}

int Sprint(Robot* r) {
    Sleep(4000);
    if (r->energy >= 20) {
        r->energy -= 20;
        r->score += 30;
        return 0;
    }
    return 1;
}

int Charge(Robot* r) {
    int time = (1 + rand() % 5) * 1000;
    Sleep(time);
    if (r->energy < 100) {
        r->energy += (time / 1000) * 10;
        if (r->energy > 100) r->energy = 100;
        return 0;
    }
    return 1;
}

int Marafon(Robot* r) {
    Sleep(10000);
    if (r->energy >= 60) {
        r->energy -= 60;
        r->score += 55;
        return 0;
    }
    return 1;
}

void Print_Trial(Robot* r, int time, int status) {
    cout << "Робот " << r->id << " | энергия - " << r->energy << " | счет - " << r->score << " : испытание ";
    if (status == 0) {
        cout << "пройдено" << endl;
    }
    else cout << " не пройдено" << endl;
}

DWORD WINAPI Threads(LPVOID r) {
    Robot* robot = (Robot*)r;
    int status = 0;

    for (int i = 0; i < arena_count; i++) {
        int time = (1 + rand() % 3) * 1000;
        Sleep(time);
        robot->status = 1;

        switch (arena[i]) {
        case 1: {
            status = Obstruction(robot);
            Print_Trial(robot, time, status);
            break;
        }
        case 2: {
            status = Sprint(robot);
            Print_Trial(robot, time, status);
            break;
        }
        case 3: {
            status = Charge(robot);
            Print_Trial(robot, time, status);
            break;
        }
        case 4: {
            status = Marafon(robot);
            Print_Trial(robot, time, status);
            break;
        }
        default: {
            cout << "Ошибка" << endl;
            break;
        }
        }

        if (i == arena_count - 1) robot->status = 2;
    }
    return 0;
}

int main()
{
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    Robot robots[10];

    int count_r;
    cout << "Введите кол-во роботов (от 3 до 10): "; cin >> count_r;

    if (count_r < 3 || count_r > 10) {
        cout << "Количество роботов должно быть от 3 до 10" << endl;
        return 1;
    }

    for (int i = 0; i < count_r; i++) {
        robots[i].energy = 60;
        robots[i].score = 0;
        robots[i].id = i + 1;
        robots[i].status = 1;
    }

    ifstream file("arena.dat", ios::binary);
    if (!file.is_open()) {
        cout << "Файл arena.dat не найден" << endl;
        return 1;
    }

    for (int i = 0; i < arena_count; i++) {
        file.read((char*)&arena[i], sizeof(arena[i]));
    }
    file.close();

    cout << "Управление роботами" << endl;
    cout << "0 - выход" << endl;
    cout << "номер - приостановка/возобновление робота" << endl;

    for (int i = 0; i < count_r; i++) {
        Sleep(500 * (i + 1));

        robots[i].hThreads = CreateThread(NULL, 0, Threads, (LPVOID)&robots[i], 0, &robots[i].idT);
        if (robots[i].hThreads == NULL) {
            cout << "Ошибка при создании потока для робота " << i + 1 << endl;
            return GetLastError();
        }
    }

    while (true) {
        if (_kbhit()) {
            int c = _getch();
            if (c == '0') {
                break;
            }
            if (c >= '1' && c <= '9') {
                int id = c - '1';
                if (id < count_r) {
                    if (robots[id].status == 0) {
                        ResumeThread(robots[id].hThreads);
                        robots[id].status = 1;
                        cout << "Робот " << id + 1 << " возобновлен" << endl;
                    }
                    else if (robots[id].status == 1) {
                        SuspendThread(robots[id].hThreads);
                        robots[id].status = 0;
                        cout << "Робот " << id + 1 << " приостановлен" << endl;
                    }
                }
            }
        }
    }

    for (int i = 0; i < count_r; i++) {
        WaitForSingleObject(robots[i].hThreads, INFINITE);
    }

    int max = 0;
    int max_s = 0;
    int max_id = 0;
    int place = 1;
    cout << "\nРезультат:" << endl;
    while (place <= count_r) {
        max = 0;
        for (int i = 0; i < count_r; i++) {
            if (robots[i].score > max) {
                max = robots[i].score;
                max_id = i;
            }
        }
        if (max_s == max) cout << place << ". Робот " << max_id + 1 << ": Ничья" << endl;
        else {
            cout << place << ". Робот " << max_id + 1 << ": " << max << " очков" << endl;
        }
        max_s = max;
        robots[max_id].score = 0;
        place++;
    }

    for (int i = 0; i < count_r; i++) {
        CloseHandle(robots[i].hThreads);
    }

    return 0;
}