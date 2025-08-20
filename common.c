#include <stdio.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

int get_terminal_width() {
    int width = 80; // 默认值
    
    #ifdef _WIN32
    // Windows系统
    HANDLE hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hStdOut != INVALID_HANDLE_VALUE) {
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        if (GetConsoleScreenBufferInfo(hStdOut, &csbi)) {
            width = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        }
    }
    #else
    // Unix/Linux/MacOS系统
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    width = w.ws_col;
    #endif
    
    return width;
}

void print_center(const char* text) {
    int terminal_width = get_terminal_width();
    int text_length = strlen(text);
    int padding = (terminal_width - text_length) / 2;
    
    // 确保padding不为负数
    if (padding < 0) padding = 0;
    
    for(int i = 0; i < padding; i++) {
        printf(" ");
    }
    printf("%s\n", text);
}
