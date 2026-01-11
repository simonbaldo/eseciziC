#include <ncurses.h>

int main() {
    // Inizializza lo schermo ncurses
    initscr();
    cbreak();             // Disattiva il buffering della riga (leggi subito i tasti)
    noecho();             // Non stampare i tasti premuti
    keypad(stdscr, TRUE); // Abilita i tasti speciali (frecce, F1, ecc.)
    curs_set(0);          // Nasconde il cursore

    // Crea una finestra (altezza, larghezza, riga_inizio, colonna_inizio)
    int h = 10, w = 40;
    int start_y = (LINES - h) / 2;
    int start_x = (COLS - w) / 2;
    WINDOW *win = newwin(h, w, start_y, start_x);

    // Disegna un bordo intorno alla finestra
    box(win, 0, 0);
    mvwprintw(win, 1, 1, "Menu Ncurses");
    mvwprintw(win, 3, 2, "Premi le FRECCE per testare");
    mvwprintw(win, 5, 2, "Premi 'q' per uscire");
    wrefresh(win); // Aggiorna la finestra per mostrare i cambiamenti

    int ch;
    while((ch = wgetch(win)) != 'q') {
        // Pulisce la riga prima di scrivere il nuovo tasto
        mvwprintw(win, 7, 2, "                    "); 
        switch(ch) {
            case KEY_UP:    mvwprintw(win, 7, 2, "Hai premuto: SU"); break;
            case KEY_DOWN:  mvwprintw(win, 7, 2, "Hai premuto: GIU'"); break;
            case KEY_LEFT:  mvwprintw(win, 7, 2, "Hai premuto: SINISTRA"); break;
            case KEY_RIGHT: mvwprintw(win, 7, 2, "Hai premuto: DESTRA"); break;
            default:        mvwprintw(win, 7, 2, "Tasto: %c", ch); break;
        }
        wrefresh(win);
    }

    // Chiude ncurses e ripristina il terminale
    endwin();
    return 0;
}
