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
    BTN_NEXT_1 = 0,
    BTN_TRASH_1,
    BTN_NEXT_2,
    BTN_TRASH_2,
    BTN_SLIDESHOW,
    BTN_PLAIN_COLOR,
    NUM_BUTTONS
};

void draw_button(Button *btn) {
    if (btn->y + btn->height > LINES || btn->x + btn->width > COLS) {
        return;
    }
    werase(btn->win);
    if (btn->focused) {
        wattron(btn->win, A_REVERSE | A_BOLD);
    }
    box(btn->win, 0, 0);
    mvwprintw(btn->win, 1, 2, "%s", btn->label);
    if (btn->focused) {
        wattroff(btn->win, A_REVERSE | A_BOLD);
    }
    wnoutrefresh(btn->win); 
}

void redraw_all(Button btns[], int count) {
    erase();                
    wnoutrefresh(stdscr);   
    for (int i = 0; i < count; i++) {
        draw_button(&btns[i]);
    }
    doupdate();             
}

void run_quiet_cmd(const char *cmd) {
    def_prog_mode();      
    endwin();             
    int ret = system(cmd);
    (void)ret;
    reset_prog_mode();    
    refresh();            
}

int main() {
    initscr();
    cbreak();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    mousemask(BUTTON1_CLICKED, NULL);

    const char *labels[NUM_BUTTONS] = {
        "NEXT WINDOW 1",
        "TRASH WINDOW 1",
        "NEXT WINDOW 2",
        "TRASH WINDOW 2",
        "SLIDESHOW",
        "PLAIN COLOR"
    };

    int coords[NUM_BUTTONS][2] = {
        {5, 10}, {10, 10},
        {5, 30}, {10, 30},
        {15, 10}, {15, 30}
    };

    Button btns[NUM_BUTTONS];
    int h = 3;

    for (int i = 0; i < NUM_BUTTONS; i++) {
        int w = strlen(labels[i]) + 4;
        btns[i] = (Button){
            .win = newwin(h, w, coords[i][0], coords[i][1]),
            .y = coords[i][0],
            .x = coords[i][1],
            .height = h,
            .width = w,
            .label = labels[i],
            .focused = true
        };
    }

    redraw_all(btns, NUM_BUTTONS);

    int ch;
    MEVENT event;
    while ((ch = getch()) != 'q') {
        if (ch == KEY_RESIZE) {
           
            for (int i = 0; i < NUM_BUTTONS; i++) {
                if (btns[i].y + btns[i].height <= LINES && btns[i].x + btns[i].width <= COLS) {
                    wresize(btns[i].win, btns[i].height, btns[i].width);
                    mvwin(btns[i].win, btns[i].y, btns[i].x);
                }
            }
            redraw_all(btns, NUM_BUTTONS);
            continue;
        }

        int clicked = -1;
        if (ch == KEY_MOUSE && getmouse(&event) == OK) {
            if (event.bstate & BUTTON1_CLICKED) {
                for (int i = 0; i < NUM_BUTTONS; i++) {
                    if (event.y >= btns[i].y && event.y < btns[i].y + btns[i].height &&
                        event.x >= btns[i].x && event.x < btns[i].x + btns[i].width) {
                        clicked = i;
                        break;
                    }
                }
            }
        }

        if (clicked != -1) {
            switch (clicked) {
                case BTN_NEXT_1:
                    run_quiet_cmd("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript "
                                  "'var d = desktops()[0]; d.currentConfigGroup = [\"Wallpaper\", \"org.kde.slideshow\", \"General\"]; "
                                  "var i = d.readConfig(\"SlideInterval\"); d.writeConfig(\"SlideInterval\", Number(i) + 1); "
                                  "d.writeConfig(\"SlideInterval\", i);' >/dev/null 2>&1");
                    break;
                case BTN_TRASH_1:
                    run_quiet_cmd("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.wallpaper 0 | sed -n 's|^Image: ||p' | xargs -d '\\n' gio trash >/dev/null 2>&1");
                    break;
                case BTN_NEXT_2:
                    run_quiet_cmd("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript "
                                  "'var d = desktops()[1]; d.currentConfigGroup = [\"Wallpaper\", \"org.kde.slideshow\", \"General\"]; "
                                  "var i = d.readConfig(\"SlideInterval\"); d.writeConfig(\"SlideInterval\", Number(i) + 1); "
                                  "d.writeConfig(\"SlideInterval\", i);' >/dev/null 2>&1");
                    break;
                case BTN_TRASH_2:
                    run_quiet_cmd("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.wallpaper 1 | sed -n 's|^Image: ||p' | xargs -d '\\n' gio trash >/dev/null 2>&1");
                    break;
                case BTN_SLIDESHOW:
                    run_quiet_cmd("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript \"desktops().forEach(d => { d.wallpaperPlugin = 'org.kde.slideshow'; });\" >/dev/null 2>&1");
                    break;
                case BTN_PLAIN_COLOR:
                    run_quiet_cmd("qdbus6 org.kde.plasmashell /PlasmaShell org.kde.PlasmaShell.evaluateScript \"desktops().forEach(d => { d.wallpaperPlugin = 'org.kde.color'; });\" >/dev/null 2>&1");
                    break;
            }
            
            redraw_all(btns, NUM_BUTTONS);
        }
    }

    for (int i = 0; i < NUM_BUTTONS; i++) {
        delwin(btns[i].win);
    }
    endwin();
    return 0;
}

