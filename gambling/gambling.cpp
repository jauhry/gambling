#define WIN32_LEAN_AND_MEAN

#include <iostream>
#include <random>
#include <windows.h>

int Random(int min, int max) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(min, max);
    return dist(gen);
}

int main()
{
    // cherries, lemon, tangerine, watermelon, grapes, bell
    unsigned int symbols[6] = {
        0x1F352,
        0x1F34B,
        0x1F34A,
        0x1F349,
        0x1F347,
        0x1F514
    };

    INPUT slash[2];
    ZeroMemory(slash, sizeof(slash));
    slash[0].type = INPUT_KEYBOARD;
    slash[0].ki.wScan = 0x35;
    slash[0].ki.dwFlags = KEYEVENTF_SCANCODE;
    slash[1].type = INPUT_KEYBOARD;
    slash[1].ki.wScan = 0x35;
    slash[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

    INPUT enter[2];
    ZeroMemory(enter, sizeof(enter));
    enter[0].type = INPUT_KEYBOARD;
    enter[0].ki.wScan = 0x1C;
    enter[0].ki.dwFlags = KEYEVENTF_SCANCODE;
    enter[1].type = INPUT_KEYBOARD;
    enter[1].ki.wScan = 0x1C;
    enter[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

    INPUT space[2];
    ZeroMemory(space, sizeof(space));
    space[0].type = INPUT_KEYBOARD;
    space[0].ki.wScan = 0x39;
    space[0].ki.dwFlags = KEYEVENTF_SCANCODE;
    space[1].type = INPUT_KEYBOARD;
    space[1].ki.wScan = 0x39;
    space[1].ki.dwFlags = KEYEVENTF_SCANCODE | KEYEVENTF_KEYUP;

    INPUT chosensymbol[4];
    ZeroMemory(chosensymbol, sizeof(chosensymbol));

    for (int i = 0; i < 4; i++) {
        chosensymbol[i].type = INPUT_KEYBOARD;
        chosensymbol[i].ki.dwFlags = KEYEVENTF_UNICODE;
    }

    chosensymbol[1].ki.dwFlags |= KEYEVENTF_KEYUP;
    chosensymbol[3].ki.dwFlags |= KEYEVENTF_KEYUP;

    ////////////////////////////////////////////////////////////////////

    bool F6WasDown = false;

    while (true) {

        bool F6IsDown = (GetAsyncKeyState(VK_F6) & 0x8000) != 0;

        if (F6IsDown && !F6WasDown) {

            SendInput(2, slash, sizeof(INPUT));

            Sleep(50);

            for (int i = 0; i < 3; i++) {

                unsigned int emoji = symbols[Random(0, 5)];

                emoji -= 0x10000;

                WORD high = 0xD800 + (emoji >> 10);
                WORD low = 0xDC00 + (emoji & 0x3FF);

                chosensymbol[0].ki.wScan = high;
                chosensymbol[1].ki.wScan = high;
                chosensymbol[2].ki.wScan = low;
                chosensymbol[3].ki.wScan = low;

                SendInput(4, chosensymbol, sizeof(INPUT));

                if (i < 2) {
                    SendInput(2, space, sizeof(INPUT));
                }

                Sleep(50);
            }

            Sleep(50);

            SendInput(2, enter, sizeof(INPUT));
        }

        F6WasDown = F6IsDown;

        Sleep(10);
    }

    return 0;
}