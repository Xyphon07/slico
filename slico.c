#include <ncurses.h>
#include <string.h>
#include <stdlib.h>
typedef struct {
    WINDOW *win;
    int y, x, height, width;
    const char *label;
    bool focused;
} Button;
enum {

pressed_btn0,
pressed_btn1,
pressed_btn2,
pressed_btn3,
pressed_DEFAULT,
};
void draw_button(Button *btn) {
    werase(btn->win);
    if (btn->focused) {
        wattron(btn->win, A_REVERSE | A_BOLD);
    }
    box(btn->win, 0, 0);
    mvwprintw(btn->win, 1, 2, "%s", btn->label);
    if (btn->focused) {
        wattroff(btn->win, A_REVERSE | A_BOLD);
    }
    wrefresh(btn->win);
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    mousemask(BUTTON1_CLICKED, NULL); // Enable left mouse clicks
    const char *text1 = "NEXT WINDOW 1";
    const char *text2 = "TRASH WINDOW 1";
    const char *text3 = "NEXT WINDOW 2";
    const char *text4 = "TRASH WINDOW 2";

    int w1 = strlen(text1) + 4;
    int w2 = strlen(text2) + 4;
    int w3 = strlen(text3) + 4;
    int w4 = strlen(text4) + 4;
    int h = 3;
    Button btn0 = { newwin(h, w1, 5, 10), 5, 10, h, w1, text1, true };
    Button btn1 = { newwin(h, w2, 10, 10), 10, 10, h, w2, text2, true };
    Button btn2 = { newwin(h, w3, 5, 30), 5, 30, h, w3, text3, true };
    Button btn3 = { newwin(h, w4, 10, 30), 10, 30, h, w4, text4, true };
    refresh();
    draw_button(&btn0);
    draw_button(&btn1);
    draw_button(&btn2);
    draw_button(&btn3);
    int ch;
    MEVENT event;
    while ((ch = getch()) != 'q') {
      int  clicked = -1;
        // Keyboard activation
        if (ch == '\n' || ch == ' ') {
            clicked = pressed_DEFAULT;
        }
        // Mouse activation
        else if (ch == KEY_MOUSE && getmouse(&event) == OK) {
            if (event.bstate & BUTTON1_CLICKED) {
                if (event.y >= btn0.y && event.y < btn0.y + btn0.height &&
                    event.x >= btn0.x && event.x < btn0.x + btn0.width) {
                    clicked = pressed_btn0;
                }
            if (event.y >= btn1.y && event.y < btn1.y + btn1.height &&
                    event.x >= btn1.x && event.x < btn1.x + btn1.width) {
                    clicked = pressed_btn1;
                }
            if (event.y >= btn2.y && event.y < btn2.y + btn2.height &&
                    event.x >= btn2.x && event.x < btn2.x + btn2.width) {
                    clicked = pressed_btn2;
                }
            if (event.y >= btn3.y && event.y < btn3.y + btn3.height &&
                    event.x >= btn3.x && event.x < btn3.x + btn3.width) {
                    clicked = pressed_btn3;
                }
           
        }
        }
        if (clicked== pressed_btn0) {
            system("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript "
       "'var d = desktops()[0]; "
       "d.currentConfigGroup = [\"Wallpaper\", \"org.kde.slideshow\", \"General\"]; "
       "var i = d.readConfig(\"SlideInterval\"); "
       "d.writeConfig(\"SlideInterval\", Number(i) + 1); "
       "d.writeConfig(\"SlideInterval\", i);' >/dev/null 2>&1");

            refresh();
        }
        if (clicked== pressed_btn1) {
            system("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.wallpaper 0 | sed -n 's|^Image: ||p' | xargs -d '\n' gio trash");

            refresh();
        }
if (clicked== pressed_btn2) {
            system("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript "
       "'var d = desktops()[1]; "
       "d.currentConfigGroup = [\"Wallpaper\", \"org.kde.slideshow\", \"General\"]; "
       "var i = d.readConfig(\"SlideInterval\"); "
       "d.writeConfig(\"SlideInterval\", Number(i) + 1); "
       "d.writeConfig(\"SlideInterval\", i);' >/dev/null 2>&1");

            refresh();
        }
if (clicked== pressed_btn3) {
            system("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.wallpaper 1 | sed -n 's|^Image: ||p' | xargs -d '\n' gio trash");

            refresh();
        }

        }
    delwin(btn0.win);
    delwin(btn1.win);
    delwin(btn2.win);
    delwin(btn3.win);
    endwin();
    return 0;
}
