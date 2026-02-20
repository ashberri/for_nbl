/**
* Name: Ashley Zhuge
* Date: Thu 19 Feb
* File: editor
**/
#include <ncurses.h>
#include <stdio.h>
#include "myfile.h"

int hex_to_rgb(const char* hex, short* r, short* g, short*b);

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("usage: myeditor <filename>\n");
        return 1;
    }

    myfile file;
    if (load(&file, argv[1]) != 0) {
        printf("%s not found\n", argv[1]);
        return 1;
    }

    /* initialize ncurses */
    initscr();
    raw();
    keypad(stdscr, TRUE); 
    noecho();

    /* change colors here! */
    if (has_colors() == TRUE) {
        short r;
        short g;
        short b;
        short br;
        short bg;
        short bb;
        start_color();
        if (can_change_color() == TRUE &&
            hex_to_rgb("#00FFFF", &r, &g, &b) == 1) {
            init_color(COLOR_CYAN, r, g, b);
        }
        if (can_change_color() == TRUE &&
            hex_to_rgb("#001133", &br, &bg, &bb) == 1) {
            init_color(COLOR_BLUE, br, bg, bb);
        }
        init_pair(1, COLOR_CYAN, COLOR_BLUE);
        wbkgd(stdscr, COLOR_PAIR(1) | ' ');
        attron(COLOR_PAIR(1));
    }

    int row = 0, col = 0;
    int scroll_offset = 0;
    int line_num_width = 1;

    if (file.num_lines > 9) {
        line_num_width = (int)snprintf(NULL, 0, "%d", file.num_lines);
    }

    while (1) {
        int line_prefix_width = line_num_width + 2;
        attrset(COLOR_PAIR(1));
        clear();
        
        // visibility on scrolling
        lineNode* curr = file.head;
        for (int i = 0; i < scroll_offset && curr; i++) curr = curr->next;
        
        for (int i = 0; i < LINES - 1 && curr; i++) {
            int line_number = scroll_offset + i + 1;
            mvprintw(i, 0, "%*d  %s", line_num_width, line_number, curr->lineText);
            curr = curr->next;
        }

        /* bottom fancy footer */
        attron(A_REVERSE);
        mvprintw(LINES - 1, 0, "Row: %d | Col: %d | File: %s", row, col, argv[1]);
        clrtoeol();
        attroff(A_REVERSE);

        move(row - scroll_offset, col + line_prefix_width);
        int ch = getch();

        /* ":" allows for commands here */
        if (ch == ':') {
            attron(A_REVERSE);
            mvprintw(LINES - 1, 0, "Row: %d | Col: %d | File: %s :", row, col, argv[1]);
            clrtoeol();
            attroff(A_REVERSE);
            refresh();
            if (getch() == 'q') break;
        }

        /* scrolling! */
        else if (ch == KEY_UP && row > 0) {
            row--;
            if (row < scroll_offset) scroll_offset--;
        }
        else if (ch == KEY_DOWN && row < file.num_lines - 1) {
            row++;
            if (row >= scroll_offset + LINES - 1) scroll_offset++;
        }
    }

    endwin();
    close(&file); 
    return 0;
}

/* ignore. just for customized styling's colors */
int hex_to_rgb(const char* hex, short* r, short* g, short* b) {
    unsigned int rr;
    unsigned int gg;
    unsigned int bb;
    int count;

    if (hex == NULL || r == NULL || g == NULL || b == NULL) {
        return 0;
    }

    if (hex[0] == '#') {
        count = sscanf(hex + 1, "%02x%02x%02x", &rr, &gg, &bb);
    } else {
        count = sscanf(hex, "%02x%02x%02x", &rr, &gg, &bb);
    }
    if (count != 3) {
        return 0;
    }

    *r = (short)(rr * 1000 / 255);
    *g = (short)(gg * 1000 / 255);
    *b = (short)(bb * 1000 / 255);
    return 1;
}
