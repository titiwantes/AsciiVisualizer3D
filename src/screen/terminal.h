#ifndef TERMINAL_H
#define TERMINAL_H

// Passe en plein écran, curseur masqué ; tout est restauré à la sortie du programme.
void initTerminal(void);
void getTerminalSize(int *width, int *height);
// Renvoie la touche pressée, ou 0 s'il n'y en a pas.
char readKey(void);

#endif
